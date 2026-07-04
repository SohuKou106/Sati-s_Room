// しゅうかくゲーム: 上から降ってくる木の実をカゴで収穫する
// 横持ちのままIMU傾き(ay)でキャラを左右移動。ボタン操作なし。
// ※傾き方向が逆の場合は updateHarvest() 内の ay の符号を反転してください。

// -----------------------------------------------------------------------
// ゲーム開始
// -----------------------------------------------------------------------
void startHarvest(uint32_t now) {
  gameRunning    = true;
  gameOver       = false;
  gameScore      = 0;
  harvestPlayerX = 120.0f;
  gameEndMs      = now + (uint32_t)HARVEST_SECS * 1000;
  for (int i = 0; i < HARVEST_NUT_MAX; i++) harvestNuts[i].active = false;
  spawnHarvestNut();
  if (feverMode) spawnHarvestNut();
  beepPlay(BEEP_SELECT, 1, now);
}

// -----------------------------------------------------------------------
// 木の実スポーン（空きスロットに1個追加）
// -----------------------------------------------------------------------
void spawnHarvestNut() {
  for (int i = 0; i < HARVEST_NUT_MAX; i++) {
    if (!harvestNuts[i].active) {
      harvestNuts[i].x      = (float)random(22, W - 22);
      harvestNuts[i].y      = 18.0f;
      harvestNuts[i].speed  = 1.2f + (float)random(60) * 0.03f;  // 1.2~3.0 px/frame
      harvestNuts[i].active = true;
      if (feverMode && random(100) < 10) {
        // フィーバー中は10%でウニ（取ってはいけない）
        harvestNuts[i].golden = false;
        harvestNuts[i].urchin = true;
      } else {
        // フィーバー中はウニ以外の50%が金のフルーツ、通常は10%
        harvestNuts[i].golden = (random(100) < (feverMode ? 50 : 10));
        harvestNuts[i].urchin = false;
      }
      return;
    }
  }
}

// -----------------------------------------------------------------------
// ゲーム更新（loop()から毎フレーム呼ぶ）
// -----------------------------------------------------------------------
void updateHarvest(uint32_t now) {
  if (!gameRunning || gameOver || activeGame != 2) return;

  // ゲーム終了チェック
  if (now >= gameEndMs) {
    gameRunning = false;
    gameOver    = true;
    gameOverMs  = now;
    if (feverMode) { if (gameScore > harvestHighScoreFever) harvestHighScoreFever = gameScore; }
    else           { if (gameScore > harvestHighScore)      harvestHighScore      = gameScore; }
    awardGameResult(gameScore, 2);
    beepPlay(BEEP_GAMEOVER, 2, now);
    return;
  }

  // IMUで傾き読み取り → プレイヤーX移動
  // landscape(rotation=1)では ay が画面左右の傾きに対応
  float ax = 0, ay = 0, az = 0;
  M5.Imu.getAccel(&ax, &ay, &az);
  const float DEAD  = 0.12f;
  const float SPEED = 11.5f;
  if      (ay >  DEAD) harvestPlayerX += (ay - DEAD) * SPEED;
  else if (ay < -DEAD) harvestPlayerX += (ay + DEAD) * SPEED;
  harvestPlayerX = constrain(harvestPlayerX, 20.0f, (float)(W - 20));

  // カゴはフィーバー中2倍サイズ（キャッチ判定も連動して拡大）
  int16_t basketTopY = HARVEST_PLAYER_Y - 23 - (feverMode ? 13 : 0);
  int16_t catchW     = feverMode ? HARVEST_CATCH_W * 2 : HARVEST_CATCH_W;
  int16_t catchYMax  = basketTopY + (feverMode ? 32 : 16);

  // ナット更新（カゴはキャラの上）
  for (int i = 0; i < HARVEST_NUT_MAX; i++) {
    if (!harvestNuts[i].active) continue;
    harvestNuts[i].y += harvestNuts[i].speed * 2.0f;

    // キャッチ判定（カゴの口付近）
    if (harvestNuts[i].y >= basketTopY && harvestNuts[i].y <= catchYMax) {
      if (fabsf(harvestNuts[i].x - harvestPlayerX) <= catchW) {
        if (harvestNuts[i].urchin) {
          // ウニは取ってはいけない：スコアダウン
          harvestNuts[i].active = false;
          gameScore = max(0, gameScore - 2);
          beepPlay(BEEP_MISS, 1, now);
          spawnHarvestNut();
          continue;
        }
        bool wasGolden = harvestNuts[i].golden;
        harvestNuts[i].active = false;
        gameScore += wasGolden ? 3 : 1;
        beepPlay(wasGolden ? BEEP_OPEN : BEEP_CATCH,
                 wasGolden ?         4 :          2, now);
        spawnHarvestNut();
        continue;
      }
    }

    // 画面外に落ちた
    if (harvestNuts[i].y > H + 8) {
      bool wasUrchin = harvestNuts[i].urchin;
      harvestNuts[i].active = false;
      if (!wasUrchin) beepPlay(BEEP_MISS, 1, now);  // ウニは avoid 成功なのでミス音なし
      spawnHarvestNut();
    }
  }

  // スコア15以上で同時2個スポーン（フィーバー中はさらに2倍）
  int wantActive = (gameScore >= 15) ? 2 : 1;
  if (feverMode) wantActive *= 2;
  int curActive = 0;
  for (int i = 0; i < HARVEST_NUT_MAX; i++) if (harvestNuts[i].active) curActive++;
  if (curActive < wantActive) spawnHarvestNut();
}

// -----------------------------------------------------------------------
// 木の実アイコン（cx, cy = 中心）
// golden=true: 金色・大きめ・キラキラ(animFで点滅)
// -----------------------------------------------------------------------
void drawNut(int16_t cx, int16_t cy, bool golden) {
  if (golden) {
    spr.fillCircle(cx, cy, 6, 0xFFE0);
    spr.drawCircle(cx, cy, 6, 0xFB20);
    spr.drawPixel(cx + 2, cy - 3, TFT_WHITE);
    spr.fillEllipse(cx + 4, cy - 8, 3, 2, 0x07C0);
    spr.drawEllipse(cx + 4, cy - 8, 3, 2, 0x03C0);
    // キラキラ（animFで交互点滅）
    if (animF & 1) {
      spr.drawPixel(cx - 8, cy,      TFT_WHITE);
      spr.drawPixel(cx - 7, cy - 1,  TFT_WHITE);
      spr.drawPixel(cx - 7, cy + 1,  TFT_WHITE);
    } else {
      spr.drawPixel(cx + 8, cy - 2,  TFT_WHITE);
      spr.drawPixel(cx + 7, cy - 1,  0xFFE0);
      spr.drawPixel(cx + 8, cy,      TFT_WHITE);
    }
  } else {
    spr.fillCircle(cx, cy, 5, 0x8200);
    spr.drawCircle(cx, cy, 5, 0x4100);
    spr.drawPixel(cx + 1, cy - 2, TFT_WHITE);
    spr.fillEllipse(cx + 3, cy - 6, 3, 2, 0x07C0);
    spr.drawEllipse(cx + 3, cy - 6, 3, 2, 0x03C0);
  }
}

// -----------------------------------------------------------------------
// ウニ（取ってはいけないフィーバー限定ハザード）
// -----------------------------------------------------------------------
void drawUrchin(int16_t cx, int16_t cy) {
  for (int a = 0; a < 8; a++) {
    float ang = (float)a * 0.7854f;  // 45度ずつ
    int16_t x2 = cx + (int16_t)(cosf(ang) * 8.0f);
    int16_t y2 = cy + (int16_t)(sinf(ang) * 8.0f);
    spr.drawLine(cx, cy, x2, y2, TFT_BLACK);
  }
  spr.fillCircle(cx, cy, 4, 0x2104);
  spr.drawCircle(cx, cy, 4, TFT_BLACK);
}

// -----------------------------------------------------------------------
// バスケット（カゴ）描画（cx = 中心X, topY = カゴ上端Y）
// -----------------------------------------------------------------------
void drawBasket(int16_t cx, int16_t topY, uint8_t scale) {
  const uint16_t C_WICKER = 0xC508;
  const uint16_t C_DARK   = 0x8A24;
  int16_t s = (int16_t)scale;

  spr.drawFastHLine(cx - 17 * s, topY,         34 * s, C_WICKER);
  spr.drawFastHLine(cx - 17 * s, topY + 1,     34 * s, C_WICKER);
  spr.drawLine(cx - 17 * s, topY + 1, cx - 13 * s, topY + 13 * s, C_WICKER);
  spr.drawLine(cx - 16 * s, topY + 1, cx - 12 * s, topY + 13 * s, C_WICKER);
  spr.drawLine(cx + 16 * s, topY + 1, cx + 12 * s, topY + 13 * s, C_WICKER);
  spr.drawLine(cx + 17 * s, topY + 1, cx + 13 * s, topY + 13 * s, C_WICKER);
  spr.drawFastHLine(cx - 13 * s, topY + 13 * s, 26 * s, C_WICKER);
  spr.drawFastHLine(cx - 13 * s, topY + 14 * s, 26 * s, C_WICKER);
  spr.drawFastHLine(cx - 16 * s, topY + 5 * s,  32 * s, C_DARK);
  spr.drawFastHLine(cx - 15 * s, topY + 9 * s,  30 * s, C_DARK);
}

// -----------------------------------------------------------------------
// ゲーム画面描画
// -----------------------------------------------------------------------
void drawHarvestScreen(uint32_t now) {
  bool isDay     = (currentHour >= 6  && currentHour < 17);
  bool isEvening = (currentHour >= 17 && currentHour < 19);
  bool isNight   = (!isDay && !isEvening);

  uint16_t C_SKY   = isDay ? (uint16_t)0x867D : isEvening ? (uint16_t)0xFCA0 : (uint16_t)0x0010;
  uint16_t C_GRASS = isNight ? (uint16_t)0x0200 : (uint16_t)0x0560;
  uint16_t C_TREE  = isNight ? (uint16_t)0x0200 : (uint16_t)0x0400;
  uint16_t C_TRUNK = isNight ? (uint16_t)0x2104 : (uint16_t)0xC508;

  spr.fillRect(0, 0,                W, HARVEST_GROUND_Y,        C_SKY);
  spr.fillRect(0, HARVEST_GROUND_Y, W, H - HARVEST_GROUND_Y,   C_GRASS);
  spr.drawFastHLine(0, HARVEST_GROUND_Y, W, 0x0300);

  // 天体
  if (isNight) {
    spr.fillCircle(208, 17, 8, 0xFFE0);
    spr.fillCircle(211, 14, 6, C_SKY);
    spr.drawPixel( 40, 12, TFT_WHITE);
    spr.drawPixel( 90,  8, 0xC618);
    spr.drawPixel(150, 18, TFT_WHITE);
  } else {
    uint16_t sunC = isEvening ? (uint16_t)0xFB20 : (uint16_t)0xFFE0;
    spr.fillCircle(208, 17, 8, sunC);
    spr.drawCircle(208, 17, 8, TFT_BLACK);
  }

  if (feverMode) {
    // フィーバー中: 6本の木を虹色（赤橙黄緑青紫）で並べる
    static const uint16_t RAINBOW_TREE[6] = {
      0xF800,  // 赤
      0xFC60,  // オレンジ
      0xFFE0,  // 黄
      0x07E0,  // 緑
      0x001F,  // 青
      0x780F,  // 紫
    };
    static const int16_t RAINBOW_TREE_X[6] = { 15, 55, 95, 145, 185, 225 };
    for (int t = 0; t < 6; t++) {
      int16_t tx = RAINBOW_TREE_X[t];
      uint16_t tc = RAINBOW_TREE[t];
      spr.fillRect(tx - 3, HARVEST_GROUND_Y - 45, 6, 45, C_TRUNK);
      spr.fillTriangle(tx - 13, HARVEST_GROUND_Y - 45, tx + 13, HARVEST_GROUND_Y - 45, tx, HARVEST_GROUND_Y - 80, tc);
      spr.drawTriangle(tx - 13, HARVEST_GROUND_Y - 45, tx + 13, HARVEST_GROUND_Y - 45, tx, HARVEST_GROUND_Y - 80, TFT_BLACK);
      spr.fillTriangle(tx - 15, HARVEST_GROUND_Y - 60, tx + 15, HARVEST_GROUND_Y - 60, tx, HARVEST_GROUND_Y - 95, tc);
      spr.drawTriangle(tx - 15, HARVEST_GROUND_Y - 60, tx + 15, HARVEST_GROUND_Y - 60, tx, HARVEST_GROUND_Y - 95, TFT_BLACK);
    }
  } else {
    // 左の木（2段の三角形で表現）
    spr.fillRect(12, HARVEST_GROUND_Y - 45, 6, 45, C_TRUNK);
    spr.fillTriangle( 2, HARVEST_GROUND_Y - 45,  28, HARVEST_GROUND_Y - 45, 15, HARVEST_GROUND_Y - 80, C_TREE);
    spr.drawTriangle( 2, HARVEST_GROUND_Y - 45,  28, HARVEST_GROUND_Y - 45, 15, HARVEST_GROUND_Y - 80, TFT_BLACK);
    spr.fillTriangle( 0, HARVEST_GROUND_Y - 60,  30, HARVEST_GROUND_Y - 60, 15, HARVEST_GROUND_Y - 95, C_TREE);
    spr.drawTriangle( 0, HARVEST_GROUND_Y - 60,  30, HARVEST_GROUND_Y - 60, 15, HARVEST_GROUND_Y - 95, TFT_BLACK);

    // 右の木
    spr.fillRect(222, HARVEST_GROUND_Y - 45, 6, 45, C_TRUNK);
    spr.fillTriangle(212, HARVEST_GROUND_Y - 45, 238, HARVEST_GROUND_Y - 45, 225, HARVEST_GROUND_Y - 80, C_TREE);
    spr.drawTriangle(212, HARVEST_GROUND_Y - 45, 238, HARVEST_GROUND_Y - 45, 225, HARVEST_GROUND_Y - 80, TFT_BLACK);
    spr.fillTriangle(210, HARVEST_GROUND_Y - 60, 239, HARVEST_GROUND_Y - 60, 225, HARVEST_GROUND_Y - 95, C_TREE);
    spr.drawTriangle(210, HARVEST_GROUND_Y - 60, 239, HARVEST_GROUND_Y - 60, 225, HARVEST_GROUND_Y - 95, TFT_BLACK);
  }

  // タイムバー（上端）
  int16_t  barMax = W - 4;
  int16_t  barW   = (int16_t)((int32_t)(gameEndMs > now ? gameEndMs - now : 0) * barMax / ((uint32_t)HARVEST_SECS * 1000));
  uint32_t remS   = (gameEndMs > now) ? (gameEndMs - now + 999) / 1000 : 0;
  uint16_t barC   = (remS <= 5) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
  spr.fillRect(2, 2, barMax, 5, 0x2945);
  if (barW > 0) spr.fillRect(2, 2, barW, 5, barC);

  // HUD（スコア）
  spr.setFont(&fonts::Font2);
  spr.setTextColor(TFT_WHITE, C_SKY);
  char hud[16];
  snprintf(hud, sizeof(hud), "%d pt", gameScore);
  spr.drawString(hud, 90, 9);

  // 木の実
  for (int i = 0; i < HARVEST_NUT_MAX; i++) {
    if (harvestNuts[i].active) {
      if (harvestNuts[i].urchin) drawUrchin((int16_t)harvestNuts[i].x, (int16_t)harvestNuts[i].y);
      else drawNut((int16_t)harvestNuts[i].x, (int16_t)harvestNuts[i].y, harvestNuts[i].golden);
    }
  }

  // キャラ（下）→ カゴ（上）の順に描画（フィーバー中はカゴ2倍サイズ）
  int16_t px = (int16_t)harvestPlayerX;
  uint8_t basketScale = feverMode ? 2 : 1;
  drawPet(spr, px, HARVEST_PLAYER_Y, animF, false, false);
  drawBasket(px, HARVEST_PLAYER_Y - 23 - (feverMode ? 13 : 0), basketScale);
}

// -----------------------------------------------------------------------
// ゲームオーバーオーバーレイ
// -----------------------------------------------------------------------
void drawHarvestOverlay() {
  const uint16_t BG = 0x0010;
  bool    hasTrophy = (newTrophyEarned > 0);
  int16_t boxH      = hasTrophy ? 64 : 48;
  spr.fillRect(28, 42, 184, boxH, BG);
  spr.drawRect(28, 42, 184, boxH, 0xFFE0);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, BG);
  char buf[28];
  snprintf(buf, sizeof(buf), "しゅうかく: %d こ！", gameScore);
  spr.drawString(buf, 40, 48);

  if (hasTrophy) {
    uint16_t tcolors[] = { 0, 0xC440, 0xC618, 0xFFE0 };
    drawTrophy(40, 64, tcolors[newTrophyEarned], true);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(tcolors[newTrophyEarned], BG);
    spr.drawString("トロフィーかくとく！", 54, 63);
  }

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  spr.drawString("A:select  B:replay", 40, hasTrophy ? 77 : 61);
}
