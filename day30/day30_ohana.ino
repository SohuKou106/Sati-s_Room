// Day 22 - おはなシュート
// 横スクロールシューティング
// BtnA: ショット（押しっぱなしで連射）
// BtnB: ボム発動（1回限り、ボスには無効）
// IMU傾きで上下左右移動

#define OHANA_SECS           35       // フェーズ1の長さ(秒)
#define OHANA_RESULT_WAIT  2000       // リザルト表示後の待機(ms)
#define OHANA_PLAYER_X1    8.0f
#define OHANA_PLAYER_X2  120.0f
#define OHANA_PLAYER_Y1    8.0f
#define OHANA_PLAYER_Y2  127.0f
#define OHANA_BASE_FIRE    500        // 基本発射間隔(ms)
#define OHANA_RAPID_STEP   100        // 連射アイテム1個ごとの短縮量(ms)
#define OHANA_RAPID_MIN    100        // 連射間隔の最小値(ms)
#define OHANA_BULLET_SPD   5.5f
#define OHANA_INVINC_MS   1500        // 被弾後の無敵時間
#define OHANA_BOSS_HP      190        // ボスの最大HP
#define OHANA_SPD_Y        6.0f       // 自機の上下移動速度（大きいほど速い）
#define OHANA_SPD_X        6.0f       // 自機の左右移動速度（大きいほど速い）
#define OHANA_IMU_DEAD     0.15f      // IMUデッドゾーン（小さいほど敏感）
#define OHANA_SPAWN_MIN   750         // 敵スポーン間隔の最小値(ms)（小さいほど頻繁）
#define OHANA_SPAWN_MAX   1600        // 敵スポーン間隔の最大値(ms)

// -----------------------------------------------------------------------
// 初期化
// -----------------------------------------------------------------------
void startOhana(uint32_t now) {
  gameRunning     = true;
  gameOver        = false;
  gameScore       = 0;
  ohanaScore      = 0;
  ohanaPhase      = OHANA_PLAY;
  ohanaLives      = 3;
  ohanaBombUsed   = false;
  ohanaPlayerX    = 30.0f;
  ohanaPlayerY    = 67.0f;
  ohanaEndMs      = now + (uint32_t)OHANA_SECS * 1000;
  ohanaNextSpawn  = now + 1200;
  ohanaLastShot   = 0;
  ohanaInvincEnd  = 0;
  ohanaPowerRapid = 0;
  ohanaPowerBig   = 0;
  ohanaPowerRows  = 1;
  ohanaBossAlive  = false;
  ohanaBossX      = 248.0f;
  ohanaBossY      = 67.0f;
  ohanaBossVY     = 1.5f;
  ohanaBossMaxHp  = feverMode ? OHANA_BOSS_HP * 3 : OHANA_BOSS_HP;
  ohanaBossHp     = ohanaBossMaxHp;
  ohanaBossLastShot = 0;
  for (int i = 0; i < OHANA_BULLET_MAX;  i++) ohanaBullets[i].active  = false;
  for (int i = 0; i < OHANA_ENEMY_MAX;   i++) ohanaEnemies[i].active  = false;
  for (int i = 0; i < OHANA_EBULLET_MAX; i++) ohanaEBullets[i].active = false;
  for (int i = 0; i < OHANA_ITEM_MAX;    i++) ohanaItems[i].active    = false;

}

// -----------------------------------------------------------------------
// ヘルパー: 弾を発射
// -----------------------------------------------------------------------
void ohanaFireBullet(uint32_t now) {
  uint16_t interval = (uint16_t)max(OHANA_RAPID_MIN, OHANA_BASE_FIRE - (int)ohanaPowerRapid * OHANA_RAPID_STEP);
  if (now - ohanaLastShot < interval) return;
  ohanaLastShot = now;
  // 列オフセット（rows=1〜5は専用パターン、フィーバーで上限なしの分は等間隔で生成）
  const float rowOfs[5][5] = {
    {   0,   0,   0,   0,   0 },
    {  -7,   7,   0,   0,   0 },
    {  -8,   0,   8,   0,   0 },
    { -12,  -4,   4,  12,   0 },
    { -12,  -6,   0,   6,  12 },
  };
  int rows = (int)ohanaPowerRows;
  for (int r = 0; r < rows; r++) {
    float ofs = (rows <= 5) ? rowOfs[rows - 1][r] : (r - (rows - 1) / 2.0f) * 7.0f;
    for (int i = 0; i < OHANA_BULLET_MAX; i++) {
      if (!ohanaBullets[i].active) {
        ohanaBullets[i].x = ohanaPlayerX + 12.0f;
        ohanaBullets[i].y = ohanaPlayerY + ofs;
        ohanaBullets[i].active = true;
        break;
      }
    }
  }
}

// -----------------------------------------------------------------------
// ヘルパー: 敵弾スポーン
// -----------------------------------------------------------------------
void ohanaSpawnEBullet(float sx, float sy, float vx, float vy) {
  for (int i = 0; i < OHANA_EBULLET_MAX; i++) {
    if (!ohanaEBullets[i].active) {
      ohanaEBullets[i] = { sx, sy, vx, vy, true };
      break;
    }
  }
}

// -----------------------------------------------------------------------
// ヘルパー: アイテムドロップ（33%確率）
// -----------------------------------------------------------------------
void ohanaDropItem(float x, float y) {
  if (!feverMode && random(3) != 0) return;
  for (int i = 0; i < OHANA_ITEM_MAX; i++) {
    if (!ohanaItems[i].active) {
      ohanaItems[i] = { x, y, true, (uint8_t)random(3) };
      break;
    }
  }
}

// -----------------------------------------------------------------------
// ヘルパー: 敵スポーン
// -----------------------------------------------------------------------
void ohanaSpawnEnemy(uint32_t now) {
  for (int i = 0; i < OHANA_ENEMY_MAX; i++) {
    if (!ohanaEnemies[i].active) {
      ohanaEnemies[i].active   = true;
      ohanaEnemies[i].x        = 250.0f;
      ohanaEnemies[i].y        = (float)random(12, 123);
      ohanaEnemies[i].type     = (uint8_t)random(2);
      ohanaEnemies[i].hp       = 1;
      ohanaEnemies[i].lastShot = now;
      if (ohanaEnemies[i].type == 0) {
        // 突撃型: 左に移動しつつプレイヤーに向かって突進
        ohanaEnemies[i].vx      = -1.2f;
        ohanaEnemies[i].vy      = 0;
        ohanaEnemies[i].targetX = (float)random(120, 175);
      } else {
        // 射撃型: 一定位置まで進んで停止、弾を撃つ
        ohanaEnemies[i].vx      = -1.5f;
        ohanaEnemies[i].vy      = 0;
        ohanaEnemies[i].targetX = (float)random(148, 198);
      }
      break;
    }
  }
}

// -----------------------------------------------------------------------
// ヘルパー: プレイヤー被弾
// -----------------------------------------------------------------------
void ohanaHitPlayer(uint32_t now) {
  if (now < ohanaInvincEnd) return;
  ohanaLives--;
  ohanaInvincEnd = now + OHANA_INVINC_MS;
  if (ohanaLives <= 0) {
    // ゲームオーバー
    gameScore   = ohanaScore;
    gameRunning = false;
    gameOver    = true;
    ohanaPhase  = OHANA_RESULT;
    if (feverMode) {
      if (ohanaScore > ohanaHighScoreFever) {
        ohanaHighScoreFever = ohanaScore;
        awardGameResult(ohanaScore, 3);
      }
    } else if (ohanaScore > ohanaHighScore) {
      ohanaHighScore = ohanaScore;
      awardGameResult(ohanaScore, 3);
    }
    beepPlay(BEEP_GAMEOVER, 2, now);
  } else {
    beepPlay(BEEP_MISS, 1, now);
  }
}

// -----------------------------------------------------------------------
// ヘルパー: 敵を1体倒す（スコア+1）
// -----------------------------------------------------------------------
void ohanaKillEnemy(int idx, uint32_t now) {
  ohanaScore++;
  gameScore = ohanaScore;
  ohanaDropItem(ohanaEnemies[idx].x, ohanaEnemies[idx].y);
  ohanaEnemies[idx].active = false;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// ヘルパー: ボス撃破（スコア+10）
// -----------------------------------------------------------------------
void ohanaKillBoss(uint32_t now) {
  ohanaScore += 10;
  ohanaScore += ohanaLives * (feverMode ? 15 : 5);  // クリアボーナス: 残りライフ×5（フィーバー中は×15）
  gameScore   = ohanaScore;
  ohanaBossAlive = false;
  gameRunning = false;
  gameOver    = true;
  ohanaPhase  = OHANA_RESULT;
  if (feverMode) { if (ohanaScore > ohanaHighScoreFever) ohanaHighScoreFever = ohanaScore; }
  else           { if (ohanaScore > ohanaHighScore)      ohanaHighScore      = ohanaScore; }
  awardGameResult(ohanaScore, 3);
  beepPlay(BEEP_OPEN, 4, now);
}

// -----------------------------------------------------------------------
// ボム発動（BtnBから呼ばれる）
// -----------------------------------------------------------------------
void ohanaUseBomb(uint32_t now) {
  if (ohanaBombUsed || !gameRunning || ohanaPhase == OHANA_RESULT) {
    beepPlay(BEEP_MISS, 1, now);
    return;
  }
  ohanaBombUsed = true;
  for (int i = 0; i < OHANA_ENEMY_MAX; i++) {
    if (ohanaEnemies[i].active) ohanaKillEnemy(i, now);
  }
  for (int i = 0; i < OHANA_EBULLET_MAX; i++) ohanaEBullets[i].active = false;
  beepPlay(BEEP_OPEN, 4, now);
}

// -----------------------------------------------------------------------
// 更新（loop()から毎フレーム呼ばれる）
// -----------------------------------------------------------------------
void updateOhana(uint32_t now) {
  if (activeGame != 3 || !gameRunning) return;

  // IMU: 傾きでプレイヤー移動
  float ax = 0, ay = 0, az = 0;
  M5.Imu.getAccel(&ax, &ay, &az);
  if (ax >  OHANA_IMU_DEAD) ohanaPlayerY += (ax - OHANA_IMU_DEAD) * OHANA_SPD_Y;
  if (ax < -OHANA_IMU_DEAD) ohanaPlayerY += (ax + OHANA_IMU_DEAD) * OHANA_SPD_Y;
  if (ay >  OHANA_IMU_DEAD) ohanaPlayerX += (ay - OHANA_IMU_DEAD) * OHANA_SPD_X;
  if (ay < -OHANA_IMU_DEAD) ohanaPlayerX += (ay + OHANA_IMU_DEAD) * OHANA_SPD_X;
  ohanaPlayerX = constrain(ohanaPlayerX, OHANA_PLAYER_X1, OHANA_PLAYER_X2);
  ohanaPlayerY = constrain(ohanaPlayerY, OHANA_PLAYER_Y1, OHANA_PLAYER_Y2);

  // BtnA 押しっぱなしで発射
  if (M5.BtnA.isPressed()) ohanaFireBullet(now);

  // プレイヤー弾を前進
  for (int i = 0; i < OHANA_BULLET_MAX; i++) {
    if (!ohanaBullets[i].active) continue;
    ohanaBullets[i].x += OHANA_BULLET_SPD;
    if (ohanaBullets[i].x > W + 5) ohanaBullets[i].active = false;
  }

  // フェーズ1: 敵スポーン（フィーバー中は出現頻度2倍）
  if (ohanaPhase == OHANA_PLAY) {
    if (now >= ohanaNextSpawn) {
      ohanaSpawnEnemy(now);
      uint16_t spMin = feverMode ? OHANA_SPAWN_MIN / 2 : OHANA_SPAWN_MIN;
      uint16_t spMax = feverMode ? OHANA_SPAWN_MAX / 2 : OHANA_SPAWN_MAX;
      ohanaNextSpawn = now + (uint32_t)random(spMin, spMax);
      if (random(3) == 0) ohanaSpawnEnemy(now);  // 2体同時スポーン
    }
    if (now >= ohanaEndMs) {
      // ボス登場（フィーバー中はHP3倍）
      ohanaPhase     = OHANA_BOSS;
      ohanaBossAlive = true;
      ohanaBossX     = 248.0f;
      ohanaBossY     = 67.0f;
      ohanaBossMaxHp = feverMode ? OHANA_BOSS_HP * 3 : OHANA_BOSS_HP;
      ohanaBossHp    = ohanaBossMaxHp;
      beepPlay(BEEP_WARN_HI, 1, now);
    }
  }

  // 敵の更新
  int16_t bHalf = (int16_t)(2 + ohanaPowerBig / 2);
  for (int i = 0; i < OHANA_ENEMY_MAX; i++) {
    if (!ohanaEnemies[i].active) continue;
    OhanaEnemy& e = ohanaEnemies[i];

    if (e.type == 0) {
      // 突撃型: targetXまで左進、その後プレイヤーのY方向へじわじわ追尾
      e.x += e.vx;
      if (e.x <= e.targetX) {
        float dy = ohanaPlayerY - e.y;
        e.vy += (dy > 0 ? 0.12f : -0.12f);
        e.vy  = constrain(e.vy, -2.5f, 2.5f);
        e.y  += e.vy;
      }
    } else {
      // 射撃型: targetXで停止して定期的に弾発射
      if (e.x > e.targetX) {
        e.x += e.vx;
      } else {
        e.x = e.targetX;
        if (now - e.lastShot >= 2000) {
          e.lastShot = now;
          float dx = ohanaPlayerX - e.x, dy = ohanaPlayerY - e.y;
          float dist = sqrtf(dx * dx + dy * dy);
          if (dist > 0) {
            float s = 2.5f / dist;
            ohanaSpawnEBullet(e.x - 8, e.y, dx * s, dy * s);
          }
        }
      }
    }

    if (e.x < -15) { e.active = false; continue; }

    // プレイヤー弾 vs 敵の当たり判定
    for (int j = 0; j < OHANA_BULLET_MAX; j++) {
      if (!ohanaBullets[j].active) continue;
      float bx = ohanaBullets[j].x, by = ohanaBullets[j].y;
      if (bx + bHalf > e.x - 9 && bx - bHalf < e.x + 9 &&
          by + bHalf > e.y - 9 && by - bHalf < e.y + 9) {
        ohanaBullets[j].active = false;
        if (--e.hp <= 0) { ohanaKillEnemy(i, now); }
        break;
      }
    }
    if (!e.active) continue;

    // 敵がプレイヤーに接触
    if (e.x - 9 < ohanaPlayerX + 8 && e.x + 9 > ohanaPlayerX - 8 &&
        e.y - 9 < ohanaPlayerY + 6 && e.y + 9 > ohanaPlayerY - 6) {
      e.active = false;
      ohanaHitPlayer(now);
    }
  }

  // 敵弾の更新
  for (int i = 0; i < OHANA_EBULLET_MAX; i++) {
    if (!ohanaEBullets[i].active) continue;
    ohanaEBullets[i].x += ohanaEBullets[i].vx;
    ohanaEBullets[i].y += ohanaEBullets[i].vy;
    if (ohanaEBullets[i].x < -5 || ohanaEBullets[i].x > W + 5 ||
        ohanaEBullets[i].y < -5 || ohanaEBullets[i].y > H + 5) {
      ohanaEBullets[i].active = false; continue;
    }
    // プレイヤーへの当たり判定
    float bx = ohanaEBullets[i].x, by = ohanaEBullets[i].y;
    if (bx > ohanaPlayerX - 9 && bx < ohanaPlayerX + 9 &&
        by > ohanaPlayerY - 7 && by < ohanaPlayerY + 7) {
      ohanaEBullets[i].active = false;
      ohanaHitPlayer(now);
    }
  }

  // アイテムの更新
  for (int i = 0; i < OHANA_ITEM_MAX; i++) {
    if (!ohanaItems[i].active) continue;
    ohanaItems[i].x -= 0.6f;
    if (ohanaItems[i].x < -6) { ohanaItems[i].active = false; continue; }
    // プレイヤーが取得
    float ix = ohanaItems[i].x, iy = ohanaItems[i].y;
    if (ix > ohanaPlayerX - 14 && ix < ohanaPlayerX + 14 &&
        iy > ohanaPlayerY - 11 && iy < ohanaPlayerY + 11) {
      uint8_t t = ohanaItems[i].type;
      if      (t == 0) ohanaPowerRapid++;
      else if (t == 1) { if (feverMode || ohanaPowerBig  < 3) ohanaPowerBig++;  }
      else             { if (feverMode || ohanaPowerRows < 5) ohanaPowerRows++; }
      ohanaItems[i].active = false;
      beepPlay(BEEP_CATCH, 2, now);
    }
  }

  // ボスの更新
  if (ohanaBossAlive) {
    // 画面内に入り込む
    if (ohanaBossX > 188.0f) ohanaBossX -= 0.8f;
    // 上下往復
    ohanaBossY += ohanaBossVY;
    if (ohanaBossY > 115.0f) { ohanaBossY = 115.0f; ohanaBossVY = -fabsf(ohanaBossVY); }
    if (ohanaBossY <  20.0f) { ohanaBossY =  20.0f; ohanaBossVY =  fabsf(ohanaBossVY); }

    // ボス弾（3方向）
    if (now - ohanaBossLastShot >= 1800) {
      ohanaBossLastShot = now;
      float dx = ohanaPlayerX - ohanaBossX, dy = ohanaPlayerY - ohanaBossY;
      float dist = sqrtf(dx * dx + dy * dy);
      if (dist > 0) {
        float s = 2.8f / dist;
        float nvx = dx * s, nvy = dy * s;
        ohanaSpawnEBullet(ohanaBossX - 13, ohanaBossY,        nvx,         nvy);
        ohanaSpawnEBullet(ohanaBossX - 13, ohanaBossY,        nvx - 0.5f,  nvy + 0.9f);
        ohanaSpawnEBullet(ohanaBossX - 13, ohanaBossY,        nvx + 0.5f,  nvy - 0.9f);
      }
    }

    // プレイヤー弾 vs ボス
    for (int j = 0; j < OHANA_BULLET_MAX; j++) {
      if (!ohanaBullets[j].active) continue;
      float bx = ohanaBullets[j].x, by = ohanaBullets[j].y;
      if (bx + bHalf > ohanaBossX - 14 && bx - bHalf < ohanaBossX + 14 &&
          by + bHalf > ohanaBossY - 14 && by - bHalf < ohanaBossY + 14) {
        ohanaBullets[j].active = false;
        if (--ohanaBossHp <= 0) { ohanaKillBoss(now); return; }
        beepPlay(BEEP_SHAKE, 1, now);
        break;
      }
    }

    // ボスとプレイヤーの接触
    if (ohanaBossX - 14 < ohanaPlayerX + 8 && ohanaBossX + 14 > ohanaPlayerX - 8 &&
        ohanaBossY - 14 < ohanaPlayerY + 6 && ohanaBossY + 14 > ohanaPlayerY - 6) {
      ohanaHitPlayer(now);
    }
  }
}

// -----------------------------------------------------------------------
// 花形を描画するヘルパー（プリコンピュート6方向）
// -----------------------------------------------------------------------
static void drawFlower(int16_t cx, int16_t cy, int8_t r, uint16_t petalCol, uint8_t af) {
  // 2フレーム交互でわずかに回転
  static const int8_t PX0[6] = {  0,  5,  5,  0, -5, -5 };
  static const int8_t PY0[6] = { -6, -3,  3,  6,  3, -3 };
  static const int8_t PX1[6] = {  3,  6,  3, -3, -6, -3 };
  static const int8_t PY1[6] = { -5,  0,  5,  5,  0, -5 };
  const int8_t* px = (af & 1) ? PX1 : PX0;
  const int8_t* py = (af & 1) ? PY1 : PY0;
  int8_t pr = (r > 5) ? r - 3 : r - 1;
  for (int i = 0; i < 6; i++) {
    spr.fillCircle(cx + px[i], cy + py[i], pr, petalCol);
  }
  spr.fillCircle(cx, cy, r, TFT_YELLOW);
}

// -----------------------------------------------------------------------
// 描画（redraw()から呼ばれる）
// -----------------------------------------------------------------------
void drawOhanaScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, 0, W, H, BG);

  // 星空背景（フィーバー中は星雲つきの豪華な夜空に）
  drawStarrySky(0xDEAD1234u, 0xBEEF5678u, W, H);

  // --- HUD (上部14px) ---
  // ライフ（ハート）
  for (int i = 0; i < 3; i++) {
    uint16_t hc = (i < ohanaLives) ? (uint16_t)0xF800 : (uint16_t)0x4208;
    spr.fillCircle(8 + i * 13, 6, 4, hc);
    if (i < ohanaLives) {
      spr.drawPixel(5 + i * 13, 4, hc);
      spr.drawPixel(11 + i * 13, 4, hc);
    }
  }
  // スコア
  spr.setFont(&fonts::Font2);
  spr.setTextColor(TFT_WHITE, BG);
  char sbuf[16]; snprintf(sbuf, sizeof(sbuf), "%dpt", ohanaScore);
  spr.drawString(sbuf, W / 2 - 10, 0);
  // ボム残弾
  if (!ohanaBombUsed) {
    spr.setTextColor(0xFFE0, BG);
    spr.drawString("B!", W - 18, 0);
  }
  // パワーアップ表示（右から左へ16px刻みで並べる）
  int16_t px = W - 44;
  if (ohanaPowerRows > 1) {
    char rbuf[5]; snprintf(rbuf, sizeof(rbuf), "x%d", ohanaPowerRows);
    spr.setTextColor(0x07E0, BG);
    spr.drawString(rbuf, px, 0); px -= 16;
  }
  if (ohanaPowerBig > 0) {
    char sbuf2[5]; snprintf(sbuf2, sizeof(sbuf2), "S%d", ohanaPowerBig);
    spr.setTextColor(0x07FF, BG);
    spr.drawString(sbuf2, px, 0); px -= 16;
  }
  if (ohanaPowerRapid > 0) {
    char rbuf[6]; snprintf(rbuf, sizeof(rbuf), "R%d", ohanaPowerRapid);
    spr.setTextColor(0xFFE0, BG);
    spr.drawString(rbuf, px, 0);
  }

  // フェーズ1: ボスまでのカウントダウン（残り5秒以下で表示）
  if (ohanaPhase == OHANA_PLAY) {
    uint32_t now2 = millis();
    if (now2 < ohanaEndMs) {
      uint32_t rem = (ohanaEndMs - now2) / 1000;
      if (rem < 5) {
        spr.setFont(&fonts::efontJA_12);
        spr.setTextColor(0xF800, BG);
        char wbuf[24]; snprintf(wbuf, sizeof(wbuf), "ボス まで%d秒！", (int)rem + 1);
        spr.drawString(wbuf, 55, H / 2 - 6);
      }
    }
  }

  // プレイヤー（無敵中は点滅）
  uint32_t now3 = millis();
  bool showPlayer = (now3 >= ohanaInvincEnd) || (((ohanaInvincEnd - now3) / 100) % 2 == 0);
  if (showPlayer) {
    drawPet(spr, (int16_t)ohanaPlayerX, (int16_t)ohanaPlayerY, animF, false, false);
  }

  // プレイヤー弾（Sアイテムを取るほど弾が大きくなる）
  int16_t bw = (int16_t)(3 + ohanaPowerBig * 2);
  int16_t bh = (int16_t)(2 + ohanaPowerBig);
  for (int i = 0; i < OHANA_BULLET_MAX; i++) {
    if (!ohanaBullets[i].active) continue;
    spr.fillRect((int16_t)ohanaBullets[i].x - bw / 2,
                 (int16_t)ohanaBullets[i].y - bh / 2, bw, bh, 0xFFE0);
  }

  // 敵（花型）
  for (int i = 0; i < OHANA_ENEMY_MAX; i++) {
    if (!ohanaEnemies[i].active) continue;
    uint16_t ec = (ohanaEnemies[i].type == 0) ? (uint16_t)0xFB9A : (uint16_t)0xCD5B;
    drawFlower((int16_t)ohanaEnemies[i].x, (int16_t)ohanaEnemies[i].y, 5, ec, animF);
  }

  // ボス（大きい花）
  if (ohanaBossAlive) {
    // HPバー
    int16_t bx = (int16_t)ohanaBossX, by2 = (int16_t)ohanaBossY;
    spr.fillRect(bx - 14, by2 - 22, 28, 4, 0x4208);
    int16_t fill = (int16_t)(28 * ohanaBossHp / ohanaBossMaxHp);
    spr.fillRect(bx - 14, by2 - 22, fill, 4, 0xF800);
    spr.drawRect(bx - 14, by2 - 22, 28, 4, TFT_WHITE);
    drawFlower(bx, by2, 11, 0xF800, animF);
    // BOSS文字
    spr.setFont(&fonts::Font2);
    spr.setTextColor(TFT_WHITE, TFT_YELLOW);
    spr.drawString("B", bx - 3, by2 - 5);
  }

  // 敵弾（赤丸）
  for (int i = 0; i < OHANA_EBULLET_MAX; i++) {
    if (!ohanaEBullets[i].active) continue;
    spr.fillCircle((int16_t)ohanaEBullets[i].x, (int16_t)ohanaEBullets[i].y, 2, 0xF800);
  }

  // アイテム（カラー正方形 + 文字）
  for (int i = 0; i < OHANA_ITEM_MAX; i++) {
    if (!ohanaItems[i].active) continue;
    static const uint16_t IC[] = { 0xFFE0, 0x07FF, 0x07E0 };
    static const char*    IL[] = { "R", "S", "+" };
    uint16_t ic = IC[ohanaItems[i].type];
    spr.fillRect((int16_t)ohanaItems[i].x - 5, (int16_t)ohanaItems[i].y - 5, 10, 10, ic);
    spr.drawRect((int16_t)ohanaItems[i].x - 5, (int16_t)ohanaItems[i].y - 5, 10, 10, TFT_BLACK);
    spr.setFont(&fonts::Font2);
    spr.setTextColor(TFT_BLACK, ic);
    spr.drawString(IL[ohanaItems[i].type], (int16_t)ohanaItems[i].x - 3, (int16_t)ohanaItems[i].y - 4);
  }

  // リザルトオーバーレイ
  if (ohanaPhase == OHANA_RESULT) {
    spr.fillRect(20, 38, 200, 60, 0x2945);
    spr.drawRect(20, 38, 200, 60, TFT_WHITE);
    spr.setFont(&fonts::efontJA_12);
    if (ohanaLives <= 0) {
      spr.setTextColor(0xF800, 0x2945);
      spr.drawString("ゲームオーバー", 48, 44);
    } else {
      spr.setTextColor(0xFFE0, 0x2945);
      spr.drawString("ボスをたおした！", 48, 44);
    }
    spr.setFont(&fonts::Font2);
    char rbuf[24]; snprintf(rbuf, sizeof(rbuf), "Score: %d pt", ohanaScore);
    spr.setTextColor(TFT_WHITE, 0x2945);
    spr.drawString(rbuf, 72, 62);
    spr.setTextColor(0x528A, 0x2945);
    spr.drawString("A:back to menu", 62, 78);
  }
}
