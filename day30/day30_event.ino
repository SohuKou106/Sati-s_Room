// Day18 さんぽイベント: 更新・描画・解決ロジック

// day18_farm.ino より前にコンパイルされるため前方宣言
extern const char*    SEED_NAMES[];
extern const uint16_t SEED_COLORS[];
extern const char*    FRUIT_NAMES[];

// -----------------------------------------------------------------------
// たねふりイベント: ナットスポーン
// -----------------------------------------------------------------------
void spawnEvSeedNut() {
  for (int i = 0; i < EV_SEED_NUT_MAX; i++) {
    if (!evSeedNuts[i].active) {
      evSeedNuts[i].x      = (float)random(22, W - 22);
      evSeedNuts[i].y      = 18.0f;
      evSeedNuts[i].speed  = 1.2f + (float)random(60) * 0.03f;
      evSeedNuts[i].active = true;
      evSeedNuts[i].golden = (random(100) < 10);
      return;
    }
  }
}

// -----------------------------------------------------------------------
// たねふりイベント: ナット更新
// -----------------------------------------------------------------------
void updateEvSeedNuts(uint32_t now) {
  for (int i = 0; i < EV_SEED_NUT_MAX; i++) {
    if (!evSeedNuts[i].active) continue;
    evSeedNuts[i].y += evSeedNuts[i].speed * 2.0f;

    if (evSeedNuts[i].y >= HARVEST_PLAYER_Y - 23 &&
        evSeedNuts[i].y <= HARVEST_PLAYER_Y - 7) {
      if (fabsf(evSeedNuts[i].x - evSeedPlayerX) <= HARVEST_CATCH_W) {
        bool wasGolden = evSeedNuts[i].golden;
        evSeedNuts[i].active = false;
        evSeedScore += wasGolden ? 3 : 1;
        beepPlay(wasGolden ? BEEP_OPEN : BEEP_CATCH,
                 wasGolden ? 4 : 2, now);
        spawnEvSeedNut();
        continue;
      }
    }
    if (evSeedNuts[i].y > H + 8) {
      evSeedNuts[i].active = false;
      beepPlay(BEEP_MISS, 1, now);
      spawnEvSeedNut();
    }
  }
  // スコア5以上で同時2個
  if (evSeedScore >= 5) {
    int cur = 0;
    for (int i = 0; i < EV_SEED_NUT_MAX; i++) if (evSeedNuts[i].active) cur++;
    if (cur < 2) spawnEvSeedNut();
  }
}

// -----------------------------------------------------------------------
// イベント解決: 分岐選択
// -----------------------------------------------------------------------
void resolveEvChoice(uint32_t now) {
  if (evChoiceCursor == 0) {
    // ひだり = たね（このマップ専用の種）
    uint8_t stype = (uint8_t)MAP_SEED_IDX[sanpoSpotIdx];
    seedStock[stype] = (uint8_t)min((int)seedStock[stype] + 2, 99);
    seedEverGot[stype] = true;
    snprintf(evResultText, sizeof(evResultText), "「%s」×2 ゲット！", SEED_NAMES[stype]);
    evResultColor = SEED_COLORS[stype];
  } else {
    // みぎ = おかね
    int32_t m = 60 + (int32_t)random(41);
    if (equippedOmamori == 0) m = (int32_t)(m * 1.5f);
    wallet += m;
    snprintf(evResultText, sizeof(evResultText), "¥%ld もらった！", (long)m);
    evResultColor = 0xFFE0;
  }
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// イベント解決: 連打おかね
// -----------------------------------------------------------------------
void resolveEvMash(uint32_t now) {
  int32_t reward = (int32_t)evMashCount * 3;
  if (equippedOmamori == 0) reward = (int32_t)(reward * 1.5f);
  wallet += reward;
  snprintf(evResultText, sizeof(evResultText), "¥%ld もらった！", (long)reward);
  evResultColor = 0xFFE0;
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// イベント解決: たねふり / おかねふり
// -----------------------------------------------------------------------
void resolveEvSeed(uint32_t now) {
  if (evSeedIsMoney) {
    int32_t reward = (int32_t)evSeedScore * 15;
    if (equippedOmamori == 0) reward = (int32_t)(reward * 1.5f);
    wallet += reward;
    snprintf(evResultText, sizeof(evResultText), "¥%ld もらった！", (long)reward);
    evResultColor = 0xFFE0;
  } else {
    for (int i = 0; i < evSeedScore; i++) {
      uint8_t rtype = (uint8_t)random(NUM_SEEDS);
      if (seedStock[rtype] < 99) seedStock[rtype]++;
      seedEverGot[rtype] = true;
    }
    snprintf(evResultText, sizeof(evResultText), "たね ×%d ゲット！", evSeedScore);
    evResultColor = 0x07E0;
  }
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// イベント解決: 汎用ショップ（購入）
// -----------------------------------------------------------------------
void resolveEvShopBuy(uint32_t now) {
  const EvShopItem& item = evShopItems[evShopCursor];
  if (wallet < item.price) { beepPlay(BEEP_MISS, 1, now); return; }
  wallet -= item.price;
  if (item.seedType == -1) {
    sanpoPower = (int16_t)min((int)sanpoPower + 100, SANPO_POWER_MAX);
    savePower();
    snprintf(evResultText, sizeof(evResultText), "さんぽパワー +100！");
    evResultColor = 0xFFE0;
  } else {
    uint8_t st = (uint8_t)item.seedType;
    seedStock[st] = (uint8_t)min((int)seedStock[st] + 1, 99);
    seedEverGot[st] = true;
    snprintf(evResultText, sizeof(evResultText), "「%s」を かった！", SEED_NAMES[st]);
    evResultColor = SEED_COLORS[st];
  }
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// イベント解決: 汎用ショップ（キャンセル/長押し）
// -----------------------------------------------------------------------
void resolveEvShopCancel(uint32_t now) {
  snprintf(evResultText, sizeof(evResultText), "なにも かわなかった");
  evResultColor = 0x528A;
  evResultEnd = now + 2000;
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_SELECT, 1, now);
}

// -----------------------------------------------------------------------
// フルーツゲットチャンス: コインスポーン
// -----------------------------------------------------------------------
void spawnEvFruitCoin(uint32_t now) {
  evFruitLane    = (int8_t)random(4);
  evFruitY       = (int16_t)random(COIN_Y_MIN, COIN_Y_MAX + 1);
  evFruitExpire  = now + COIN_LIFE;
  evFruitVisible = true;
}

// -----------------------------------------------------------------------
// イベント解決: フルーツゲットチャンス
// -----------------------------------------------------------------------
void resolveEvFruitGame(uint32_t now) {
  evFruitVisible = false;
  static const uint8_t FRUIT_TYPES[3] = { 6, 7, 8 };  // ブルーベリー/いちご/さくらんぼ
  for (int i = 0; i < evFruitScore; i++) {
    uint8_t rtype = FRUIT_TYPES[random(3)];
    if (seedStock[rtype] < 99) seedStock[rtype]++;
    seedEverGot[rtype] = true;
  }
  snprintf(evResultText, sizeof(evResultText), "フルーツ ×%d ゲット！", evFruitScore);
  evResultColor = 0xF81F;
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// ウニがふってきた: スポーン
// -----------------------------------------------------------------------
void spawnEvUrchin() {
  for (int i = 0; i < EV_URCHIN_MAX; i++) {
    if (!evUrchins[i].active) {
      evUrchins[i].x      = (float)random(22, W - 22);
      evUrchins[i].y      = 18.0f;
      evUrchins[i].speed  = 1.5f + (float)random(50) * 0.03f;
      evUrchins[i].active = true;
      return;
    }
  }
}

// -----------------------------------------------------------------------
// ウニがふってきた: 更新（IMU移動・当たり判定・1秒ごとの加点）
// -----------------------------------------------------------------------
void updateEvUrchin(uint32_t now) {
  float ax = 0, ay = 0, az = 0;
  M5.Imu.getAccel(&ax, &ay, &az);
  const float DEAD = 0.12f, SPEED = 11.5f;
  if      (ay >  DEAD) evUrchinPlayerX += (ay - DEAD) * SPEED;
  else if (ay < -DEAD) evUrchinPlayerX += (ay + DEAD) * SPEED;
  evUrchinPlayerX = constrain(evUrchinPlayerX, 20.0f, (float)(W - 20));

  for (int i = 0; i < EV_URCHIN_MAX; i++) {
    if (!evUrchins[i].active) continue;
    evUrchins[i].y += evUrchins[i].speed * 2.0f;

    if (evUrchins[i].y >= HARVEST_PLAYER_Y - 23 && evUrchins[i].y <= HARVEST_PLAYER_Y - 7 &&
        fabsf(evUrchins[i].x - evUrchinPlayerX) <= HARVEST_CATCH_W) {
      evUrchins[i].active = false;
      if (!evUrchinHitFlag) { evUrchinHitFlag = true; beepPlay(BEEP_MISS, 1, now); }
      spawnEvUrchin();
      continue;
    }
    if (evUrchins[i].y > H + 8) {
      evUrchins[i].active = false;
      spawnEvUrchin();
    }
  }
  int activeCount = 0;
  for (int i = 0; i < EV_URCHIN_MAX; i++) if (evUrchins[i].active) activeCount++;
  if (activeCount < 2) spawnEvUrchin();

  if (now >= evUrchinNextTick) {
    if (!evUrchinHitFlag) {
      evUrchinReward = (int16_t)min((int)evUrchinReward + 1, 6);
      beepPlay(BEEP_CATCH, 1, now);
    }
    evUrchinHitFlag   = false;
    evUrchinNextTick += 1000;
  }
  if (now >= evUrchinEndMs) resolveEvUrchin(now);
}

// -----------------------------------------------------------------------
// イベント解決: ウニがふってきた
// -----------------------------------------------------------------------
void resolveEvUrchin(uint32_t now) {
  seedStock[3] = (uint8_t)min((int)seedStock[3] + evUrchinReward, 99);  // わかめ
  seedEverGot[3] = true;
  snprintf(evResultText, sizeof(evResultText), "わかめ ×%d かくとく！", evUrchinReward);
  evResultColor = 0x0380;
  evResultEnd = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_CATCH, 2, now);
}

// -----------------------------------------------------------------------
// いねかり: 横スライド評価の解決
// -----------------------------------------------------------------------
void resolveEvInekari(uint32_t now) {
  float avgAY   = (inekariFrames > 0) ? (inekariSumAY / inekariFrames) : 0;
  float wobble  = (inekariFrames > 0) ? ((inekariSumAX + inekariSumAZ) / inekariFrames) : 0;
  int8_t grade;
  if (avgAY < 0.25f) {
    grade = 1;  // ほとんどスライドしていない
  } else {
    float ratio = avgAY / (avgAY + wobble + 0.001f);
    if      (ratio >= 0.80f) grade = 5;
    else if (ratio >= 0.65f) grade = 4;
    else if (ratio >= 0.50f) grade = 3;
    else if (ratio >= 0.35f) grade = 2;
    else                      grade = 1;
  }
  static const char* GRADE_MSG[6] = { "", "ぐらぐら…", "まあまあ！", "いいかんじ！", "じょうず！", "かんぺき！" };
  seedStock[4] = (uint8_t)min((int)seedStock[4] + grade, 99);  // むぎ
  seedEverGot[4] = true;
  snprintf(evResultText, sizeof(evResultText), "%s むぎ×%d ゲット！", GRADE_MSG[grade], grade);
  evResultColor = 0xFFE0;
  evResultEnd   = now + 2500;
  saveProgress();
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(grade >= 4 ? BEEP_OPEN : BEEP_CATCH, grade >= 4 ? 4 : 2, now);
}

// -----------------------------------------------------------------------
// いねかり描画（準備待ち→スライド評価）
// -----------------------------------------------------------------------
void drawEvInekariOverlay(uint32_t now, uint16_t BG, int16_t ROAD_B) {
  drawPet(spr, W / 2, ROAD_B - 16, animF, false, false);

  if (inekariPhase == 0) {
    spr.fillRoundRect(8, 8, 224, 62, 4, BG);
    spr.drawRoundRect(8, 8, 224, 62, 4, TFT_WHITE);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0xFFE0, BG);
    spr.drawString("いねかり", 16, 12);
    spr.setTextColor(TFT_WHITE, BG);
    spr.drawString("真横にスライド！", 16, 32);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x528A, BG);
    const char* hint = "A:じゅんびOK!";
    spr.drawString(hint, (W - (int16_t)spr.textWidth(hint)) / 2, 54);
  } else {
    spr.fillRoundRect(8, 8, 224, 62, 4, BG);
    spr.drawRoundRect(8, 8, 224, 62, 4, 0x07E0);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x07E0, BG);
    const char* title = "いまだ！まっすぐスライド！";
    spr.drawString(title, (W - (int16_t)spr.textWidth(title)) / 2, 12);

    uint32_t remMs = (inekariSlideEnd > now) ? (inekariSlideEnd - now) : 0;
    int16_t  barW  = (int16_t)((int32_t)remMs * (W - 24) / EV_INEKARI_SLIDE_MS);
    uint16_t barC  = (remMs < 500) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
    spr.fillRect(12, 40, W - 24, 8, 0x2945);
    if (barW > 0) spr.fillRect(12, 40, barW, 8, barC);

    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, BG);
    const char* hint2 = "<<--  --->>";
    spr.drawString(hint2, (W - (int16_t)spr.textWidth(hint2)) / 2, 54);
  }
}

// -----------------------------------------------------------------------
// イベント解決: 取引マンに あいさつする / 長押しキャンセル
// -----------------------------------------------------------------------
void resolveEvTraderGreet(uint32_t now) {
  snprintf(evResultText, sizeof(evResultText), "あいさつをした");
  evResultColor = TFT_WHITE;
  evResultEnd = now + 2000;
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_SELECT, 1, now);
}

// -----------------------------------------------------------------------
// イベント解決: 取引マンとの取引（キャンセル/長押し）
// -----------------------------------------------------------------------
void resolveEvTradeCancel(uint32_t now) {
  snprintf(evResultText, sizeof(evResultText), "とりひき しなかった");
  evResultColor = 0x528A;
  evResultEnd = now + 2000;
  appMode = MODE_SANPO_EVENT_RESULT;
  beepPlay(BEEP_SELECT, 1, now);
}

// -----------------------------------------------------------------------
// イベント解決: 取引マンとの取引（実行）
// -----------------------------------------------------------------------
void resolveEvTrade2(uint32_t now) {
  const TradeOffer& offer = TRADE_OFFERS[evTradeOffers[evTradeCursor]];
  bool canAfford = (farmFruits[offer.fruitIdx] >= (int)offer.fruitCost);
  if (offer.fruit2Idx >= 0) canAfford = canAfford && (farmFruits[offer.fruit2Idx] >= (int)offer.fruit2Cost);
  bool alreadyOwned;
  if      (offer.rewardType == 0) alreadyOwned = ownedHat[offer.rewardIdx];
  else if (offer.rewardType == 1) alreadyOwned = ownedBody[offer.rewardIdx];
  else                             alreadyOwned = ownedSpray[offer.rewardIdx];

  if (canAfford && !alreadyOwned) {
    farmFruits[offer.fruitIdx] -= offer.fruitCost;
    if (offer.fruit2Idx >= 0) farmFruits[offer.fruit2Idx] -= offer.fruit2Cost;
    const char* rewardName;
    if      (offer.rewardType == 0) { ownedHat[offer.rewardIdx]   = true; rewardName = HAT_NAMES[offer.rewardIdx]; }
    else if (offer.rewardType == 1) { ownedBody[offer.rewardIdx]  = true; rewardName = BODY_ACC_NAMES[offer.rewardIdx]; }
    else                             { ownedSpray[offer.rewardIdx] = true; rewardName = SPRAY_NAMES[offer.rewardIdx]; }
    snprintf(evResultText, sizeof(evResultText), "「%s」を てにいれた！", rewardName);
    evResultColor = 0xFFE0;
    evResultEnd = now + 2500;
    saveProgress();
    appMode = MODE_SANPO_EVENT_RESULT;
    beepPlay(BEEP_OPEN, 4, now);
  } else {
    beepPlay(BEEP_MISS, 1, now);
  }
}

// -----------------------------------------------------------------------
// コインアイコン（おかねふり用）
// -----------------------------------------------------------------------
void drawEvCoinIcon(int16_t cx, int16_t cy, bool golden) {
  if (golden) {
    spr.fillCircle(cx, cy, 7, 0xFFE0);
    spr.drawCircle(cx, cy, 7, 0xFB20);
    spr.fillCircle(cx - 2, cy - 2, 2, TFT_WHITE);
    if (animF & 1) {
      spr.drawPixel(cx - 9, cy,     TFT_WHITE);
      spr.drawPixel(cx - 8, cy - 1, TFT_WHITE);
    } else {
      spr.drawPixel(cx + 9, cy - 2, TFT_WHITE);
      spr.drawPixel(cx + 8, cy - 1, 0xFFE0);
    }
  } else {
    spr.fillCircle(cx, cy, 6, 0xFFE0);
    spr.drawCircle(cx, cy, 6, 0xC480);
    spr.fillCircle(cx - 2, cy - 2, 2, TFT_WHITE);
  }
}

// -----------------------------------------------------------------------
// ウニアイコン（ウニがふってきた用）
// -----------------------------------------------------------------------
void drawEvUrchinIcon(int16_t cx, int16_t cy) {
  const uint16_t C = 0x4010;  // 暗い紫
  spr.fillCircle(cx, cy, 5, C);
  spr.drawLine(cx,     cy - 7, cx,     cy - 3, TFT_BLACK);
  spr.drawLine(cx,     cy + 3, cx,     cy + 7, TFT_BLACK);
  spr.drawLine(cx - 7, cy,     cx - 3, cy,     TFT_BLACK);
  spr.drawLine(cx + 3, cy,     cx + 7, cy,     TFT_BLACK);
  spr.drawLine(cx - 5, cy - 5, cx - 2, cy - 2, TFT_BLACK);
  spr.drawLine(cx + 5, cy - 5, cx + 2, cy - 2, TFT_BLACK);
  spr.drawLine(cx - 5, cy + 5, cx - 2, cy + 2, TFT_BLACK);
  spr.drawLine(cx + 5, cy + 5, cx + 2, cy + 2, TFT_BLACK);
}

// -----------------------------------------------------------------------
// 汎用ショップイベント描画（野菜直売所/きのこやさん/フルーツやさん/クレープ）
// -----------------------------------------------------------------------
void drawEvShopOverlay(uint32_t now, uint16_t BG) {
  const int16_t ROW_H = 22;
  const int16_t boxY  = 8;
  const int16_t boxH  = 20 + evShopCount * ROW_H;
  spr.fillRoundRect(8, boxY, 224, boxH, 4, BG);
  spr.drawRoundRect(8, boxY, 224, boxH, 4, TFT_WHITE);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  spr.drawString(evShopTitle, 16, boxY + 4);

  int16_t listY = boxY + 18;
  for (int i = 0; i < evShopCount; i++) {
    const EvShopItem& item = evShopItems[i];
    int16_t  iy  = listY + i * ROW_H;
    bool     sel = (evShopCount > 1) && (i == evShopCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(12, iy, 216, ROW_H - 2, rbg);

    bool        afford = (wallet >= item.price);
    const char* name   = (item.seedType == -1) ? "さんぽパワー +100" : SEED_NAMES[item.seedType];
    uint16_t    nameC  = afford ? (uint16_t)TFT_WHITE : (uint16_t)0x4208;
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(nameC, rbg);
    spr.drawString(name, 18, iy + 4);

    char pbuf[12];
    snprintf(pbuf, sizeof(pbuf), "¥%ld", (long)item.price);
    spr.setTextColor(afford ? (uint16_t)0xFFE0 : (uint16_t)0xF800, rbg);
    spr.drawString(pbuf, 224 - 4 - (int16_t)spr.textWidth(pbuf), iy + 4);
  }

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0x528A, BG);
  const char* hint = "A:こうにゅう　ながおし:やめる";
  spr.drawString(hint, (W - (int16_t)spr.textWidth(hint)) / 2, boxY + boxH + 4);
}

// -----------------------------------------------------------------------
// フルーツゲットチャンス描画（コインあつめ式）
// -----------------------------------------------------------------------
void drawEvFruitGameOverlay(uint32_t now) {
  spr.fillRect(0, 0, W, 18, 0x0010);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, 0x0010);
  spr.drawString("フルーツゲットチャンス！", 4, 1);

  spr.setFont(&fonts::Font2);
  char scoreBuf[12];
  snprintf(scoreBuf, sizeof(scoreBuf), "%d pt", evFruitScore);
  spr.setTextColor(0xFFE0, 0x0010);
  spr.drawString(scoreBuf, W - (int16_t)spr.textWidth(scoreBuf) - 4, 4);

  uint32_t remMs = (evFruitEnd > now) ? (evFruitEnd - now) : 0;
  int16_t  barW  = (int16_t)((int32_t)remMs * (W - 4) / ((uint32_t)EV_FRUIT_SECS * 1000));
  uint16_t barC  = (remMs < 2000) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
  spr.fillRect(2, 13, W - 4, 4, 0x2945);
  if (barW > 0) spr.fillRect(2, 13, barW, 4, barC);

  for (int i = 0; i < 4; i++) {
    bool     active = (i == evFruitPlayerPos);
    uint16_t lc     = active ? (uint16_t)0x2945 : (uint16_t)0x1082;
    spr.fillRect(LANE_X[i] - 28, H - 10, 56, 9, lc);
    if (active) spr.drawRect(LANE_X[i] - 28, H - 10, 56, 9, 0x528A);
  }

  if (evFruitVisible) {
    uint32_t rem = (evFruitExpire > now) ? (evFruitExpire - now) : 0;
    if (rem > 400 || (now / 150) & 1) {
      spr.fillCircle(LANE_X[evFruitLane], evFruitY, 7, 0xF81F);
      spr.drawCircle(LANE_X[evFruitLane], evFruitY, 7, TFT_BLACK);
      spr.fillCircle(LANE_X[evFruitLane] - 2, evFruitY - 2, 2, TFT_WHITE);
    }
  }

  drawPet(spr, LANE_X[evFruitPlayerPos], PLAYER_Y, animF, false, false);
}

// -----------------------------------------------------------------------
// ウニがふってきた描画（回避ゲーム）
// -----------------------------------------------------------------------
void drawEvUrchinOverlay(uint32_t now) {
  spr.fillRect(0, 0, W, 18, 0x0010);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, 0x0010);
  spr.drawString("ウニがふってきた！", 4, 1);

  spr.setFont(&fonts::efontJA_12);
  char buf[16];
  snprintf(buf, sizeof(buf), "わかめ×%d", evUrchinReward);
  spr.setTextColor(0x0380, 0x0010);
  spr.drawString(buf, W - (int16_t)spr.textWidth(buf) - 4, 2);

  uint32_t remMs = (evUrchinEndMs > now) ? (evUrchinEndMs - now) : 0;
  int16_t  barW  = (int16_t)((int32_t)remMs * (W - 4) / ((uint32_t)EV_URCHIN_SECS * 1000));
  uint16_t barC  = (remMs < 2000) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
  spr.fillRect(2, 13, W - 4, 4, 0x2945);
  if (barW > 0) spr.fillRect(2, 13, barW, 4, barC);

  for (int i = 0; i < EV_URCHIN_MAX; i++) {
    if (evUrchins[i].active)
      drawEvUrchinIcon((int16_t)evUrchins[i].x, (int16_t)evUrchins[i].y);
  }

  int16_t px = (int16_t)evUrchinPlayerX;
  drawPet(spr, px, HARVEST_PLAYER_Y, animF, false, false);
}

// -----------------------------------------------------------------------
// 取引マンと出会った（とりひき/あいさつ選択）描画
// -----------------------------------------------------------------------
void drawEvTraderQOverlay(uint32_t now, uint16_t BG, int16_t ROAD_B) {
  drawPet(spr, 95, ROAD_B - 16, animF, false, false);
  drawTrader(140, ROAD_B, animF, false);

  spr.fillRoundRect(8, 8, 224, 62, 4, BG);
  spr.drawRoundRect(8, 8, 224, 62, 4, TFT_WHITE);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, BG);
  spr.drawString("取引マンと出会った！", 16, 12);

  uint16_t lbg = (evTraderChoiceCursor == 0) ? (uint16_t)0x07C0 : (uint16_t)0x2945;
  uint16_t lfg = (evTraderChoiceCursor == 0) ? TFT_BLACK : TFT_WHITE;
  spr.fillRoundRect(12, 30, 104, 36, 3, lbg);
  spr.drawRoundRect(12, 30, 104, 36, 3, evTraderChoiceCursor == 0 ? TFT_WHITE : (uint16_t)0x4208);
  spr.setTextColor(lfg, lbg);
  spr.drawString("とりひきする", 16, 40);

  uint16_t rbg = (evTraderChoiceCursor == 1) ? (uint16_t)0xA540 : (uint16_t)0x2945;
  uint16_t rfg = (evTraderChoiceCursor == 1) ? TFT_BLACK : TFT_WHITE;
  spr.fillRoundRect(124, 30, 104, 36, 3, rbg);
  spr.drawRoundRect(124, 30, 104, 36, 3, evTraderChoiceCursor == 1 ? TFT_WHITE : (uint16_t)0x4208);
  spr.setTextColor(rfg, rbg);
  spr.drawString("あいさつする", 128, 40);

  if (evTraderChoiceCursor == 0) {
    spr.fillTriangle(104, 44, 118, 38, 118, 50, 0x07E0);
  } else {
    spr.fillTriangle(118, 38, 118, 50, 132, 44, 0xFFE0);
  }

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  spr.drawString("B:sel  A:go!", 82, 125);
}

// -----------------------------------------------------------------------
// 取引マンとの取引（オファー選択）描画
// -----------------------------------------------------------------------
void drawEvTrade2Overlay(uint32_t now, uint16_t BG) {
  spr.fillRect(0, 0, W, H, BG);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFCC0, BG);
  const char* hdr = "とりひき";
  spr.drawString(hdr, (W - (int16_t)spr.textWidth(hdr)) / 2, 2);

  const int16_t CARD_H = 48;
  for (int i = 0; i < 2; i++) {
    const TradeOffer& offer = TRADE_OFFERS[evTradeOffers[i]];
    bool canAfford = (farmFruits[offer.fruitIdx] >= (int)offer.fruitCost);
    if (offer.fruit2Idx >= 0) canAfford = canAfford && (farmFruits[offer.fruit2Idx] >= (int)offer.fruit2Cost);
    bool alreadyOwned;
    if      (offer.rewardType == 0) alreadyOwned = ownedHat[offer.rewardIdx];
    else if (offer.rewardType == 1) alreadyOwned = ownedBody[offer.rewardIdx];
    else                             alreadyOwned = ownedSpray[offer.rewardIdx];

    int16_t  iy    = 18 + i * (CARD_H + 3);
    uint16_t rowBg = (evTradeCursor == i) ? (uint16_t)0x2945 : BG;
    uint16_t rowBd = (evTradeCursor == i) ? TFT_WHITE : (uint16_t)0x4208;
    uint16_t textC = (canAfford && !alreadyOwned) ? TFT_WHITE : (uint16_t)0x4208;

    spr.fillRoundRect(10, iy, W - 20, CARD_H, 3, rowBg);
    spr.drawRoundRect(10, iy, W - 20, CARD_H, 3, rowBd);
    if (evTradeCursor == i)
      spr.fillTriangle(16, iy + 18, 16, iy + 26, 23, iy + 22, 0xFFE0);

    const char* rname;
    if      (offer.rewardType == 0) rname = HAT_NAMES[offer.rewardIdx];
    else if (offer.rewardType == 1) rname = BODY_ACC_NAMES[offer.rewardIdx];
    else                             rname = SPRAY_NAMES[offer.rewardIdx];

    char line1[48], line2[40];
    if (offer.fruit2Idx >= 0) {
      snprintf(line1, sizeof(line1), "%s×%d + %s×%d",
               FRUIT_NAMES[offer.fruitIdx], (int)offer.fruitCost,
               FRUIT_NAMES[offer.fruit2Idx], (int)offer.fruit2Cost);
    } else {
      snprintf(line1, sizeof(line1), "%s×%d", FRUIT_NAMES[offer.fruitIdx], (int)offer.fruitCost);
    }
    snprintf(line2, sizeof(line2), "→ %s", rname);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(textC, rowBg);
    spr.drawString(line1, 28, iy + 6);
    spr.drawString(line2, 28, iy + 28);

    const char* statusTxt;
    uint16_t    statusC;
    if (alreadyOwned)   { statusTxt = "もってる";   statusC = TFT_WHITE; }
    else if (canAfford) { statusTxt = "こうかん！"; statusC = 0xFFE0;   }
    else                 { statusTxt = "たりない";   statusC = 0xF800;   }
    spr.setTextColor(statusC, rowBg);
    spr.drawString(statusTxt, W - 20 - (int16_t)spr.textWidth(statusTxt) - 8, iy + 16);
  }

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  const char* hint = "A:select  Bhold:cancel";
  spr.drawString(hint, (W - (int16_t)spr.textWidth(hint)) / 2, 124);
}

// -----------------------------------------------------------------------
// イベントオーバーレイ描画（さんぽ背景の上に重ねる）
// -----------------------------------------------------------------------
void drawSanpoEventOverlay(uint32_t now) {
  const uint16_t BG  = 0x000F;
  const int16_t  ROAD_B = 102;   // drawSanpoBg と合わせる

  if (appMode == MODE_SANPO_EVENT_ALERT) {
    // ペット中央 + ！吹き出し
    int16_t px = W / 2;
    int16_t py = ROAD_B - 16;
    drawPet(spr, px, py, animF, false, false);
    // 吹き出し本体
    spr.fillRoundRect(px - 12, py - 44, 24, 24, 3, 0xFFE0);
    spr.drawRoundRect(px - 12, py - 44, 24, 24, 3, TFT_BLACK);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_BLACK, 0xFFE0);
    spr.drawString("！", px - 6, py - 41);
    // 吹き出し下三角
    spr.fillTriangle(px - 4, py - 22, px + 4, py - 22, px, py - 16, 0xFFE0);
    spr.drawLine(px - 4, py - 22, px, py - 16, TFT_BLACK);
    spr.drawLine(px + 4, py - 22, px, py - 16, TFT_BLACK);

  } else if (appMode == MODE_SANPO_EVENT_CHOICE) {
    // ペット
    drawPet(spr, W / 2, ROAD_B - 16, animF, false, false);

    // メインボックス
    spr.fillRoundRect(8, 8, 224, 62, 4, BG);
    spr.drawRoundRect(8, 8, 224, 62, 4, TFT_WHITE);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_WHITE, BG);
    const char* title = "みちが わかれている......";
    spr.drawString(title, 16, 12);

    // 左ボックス (ひだり = たね)
    uint16_t lbg = (evChoiceCursor == 0) ? (uint16_t)0x07C0 : (uint16_t)0x2945;
    uint16_t lfg = (evChoiceCursor == 0) ? TFT_BLACK : TFT_WHITE;
    spr.fillRoundRect(12, 30, 104, 36, 3, lbg);
    spr.drawRoundRect(12, 30, 104, 36, 3,
      evChoiceCursor == 0 ? TFT_WHITE : (uint16_t)0x4208);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(lfg, lbg);
    spr.drawString("ひだりへ", 16, 32);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(lfg, lbg);
    uint8_t stype = (uint8_t)MAP_SEED_IDX[sanpoSpotIdx];
    char lbuf[24];
    snprintf(lbuf, sizeof(lbuf), "たね(%s)x2", SEED_NAMES[stype]);
    spr.drawString(lbuf, 16, 48);

    // 右ボックス (みぎ = おかね)
    uint16_t rbg = (evChoiceCursor == 1) ? (uint16_t)0xA540 : (uint16_t)0x2945;
    uint16_t rfg = (evChoiceCursor == 1) ? TFT_BLACK : TFT_WHITE;
    spr.fillRoundRect(124, 30, 104, 36, 3, rbg);
    spr.drawRoundRect(124, 30, 104, 36, 3,
      evChoiceCursor == 1 ? TFT_WHITE : (uint16_t)0x4208);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(rfg, rbg);
    spr.drawString("みぎへ", 128, 32);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(rfg, rbg);
    spr.drawString("おかね 60-100", 128, 48);

    // カーソル矢印（ひだり選択:←  みぎ選択:→）
    if (evChoiceCursor == 0) {
      spr.fillTriangle(104, 44, 118, 38, 118, 50, 0x07E0);  // tip左, base右 →←
    } else {
      spr.fillTriangle(118, 38, 118, 50, 132, 44, 0xFFE0);  // base左, tip右 →→
    }

    // ヒント
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, BG);
    spr.drawString("B:sel  A:go!", 82, 125);

  } else if (appMode == MODE_SANPO_EVENT_MASH) {
    // ペット
    drawPet(spr, W / 2, ROAD_B - 16, animF, false, false);

    spr.fillRoundRect(8, 4, 224, 82, 4, BG);
    spr.drawRoundRect(8, 4, 224, 82, 4, 0xFFE0);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0xFFE0, BG);
    const char* title2 = "おかねが うまってる！";
    spr.drawString(title2, (W - (int16_t)spr.textWidth(title2)) / 2, 8);

    // 報酬額（大きく）— Font4 は ¥ 非対応なので数値のみ Font4、¥ は efontJA_12
    char countBuf[12];
    snprintf(countBuf, sizeof(countBuf), "%d", evMashCount * 3);
    spr.setFont(&fonts::Font4);
    int16_t cw = (int16_t)spr.textWidth(countBuf);
    int16_t numX = (W - cw) / 2;
    spr.setTextColor(0xFFE0, BG);
    spr.drawString(countBuf, numX, 26);
    spr.setFont(&fonts::efontJA_12);
    spr.drawString("¥", numX - 14, 34);

    // タイムバー
    uint32_t remMs = (evMashEnd > now) ? (evMashEnd - now) : 0;
    int16_t  barW  = (int16_t)((int32_t)remMs * (W - 24) / ((uint32_t)EV_MASH_SECS * 1000));
    uint16_t barC  = (remMs < 2000) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
    spr.fillRect(12, 60, W - 24, 8, 0x2945);
    if (barW > 0) spr.fillRect(12, 60, barW, 8, barC);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x528A, BG);
    const char* hint = "A / B れんだ！";
    spr.drawString(hint, (W - (int16_t)spr.textWidth(hint)) / 2, 72);

  } else if (appMode == MODE_SANPO_EVENT_SEED) {
    // たねふり/おかねふりゲーム: ヘッダー(18px) → タイトル(y=1) + スコア(y=3) → バー(y=13)
    spr.fillRect(0, 0, W, 18, 0x0010);

    // タイトル（左）
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_WHITE, 0x0010);
    spr.drawString(evSeedIsMoney ? "おかねがふってきた！" : "たねがふってきた！", 4, 1);

    // スコア（右）Font2=8px → y=3〜11、バーと重ならない
    spr.setFont(&fonts::Font2);
    char scoreBuf[12];
    snprintf(scoreBuf, sizeof(scoreBuf), "%d pt", evSeedScore);
    int16_t sw = (int16_t)spr.textWidth(scoreBuf);
    spr.setTextColor(0xFFE0, 0x0010);
    spr.drawString(scoreBuf, W - sw - 4, 3);

    // タイムバー（タイトル行の下: y=13〜17）
    uint32_t remMs = (evSeedEnd > now) ? (evSeedEnd - now) : 0;
    int16_t  barW  = (int16_t)((int32_t)remMs * (W - 4) / ((uint32_t)EV_SEED_SECS * 1000));
    uint16_t barC  = (remMs < 3000) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
    spr.fillRect(2, 13, W - 4, 4, 0x2945);
    if (barW > 0) spr.fillRect(2, 13, barW, 4, barC);

    // ナット/コイン描画
    for (int i = 0; i < EV_SEED_NUT_MAX; i++) {
      if (!evSeedNuts[i].active) continue;
      if (evSeedIsMoney) drawEvCoinIcon((int16_t)evSeedNuts[i].x, (int16_t)evSeedNuts[i].y, evSeedNuts[i].golden);
      else               drawNut((int16_t)evSeedNuts[i].x, (int16_t)evSeedNuts[i].y, evSeedNuts[i].golden);
    }

    // ペット + カゴ
    int16_t px = (int16_t)evSeedPlayerX;
    drawPet(spr, px, HARVEST_PLAYER_Y, animF, false, false);
    drawBasket(px, HARVEST_PLAYER_Y - 23, 1);

  } else if (appMode == MODE_SANPO_EVENT_SHOP) {
    drawEvShopOverlay(now, BG);

  } else if (appMode == MODE_SANPO_EVENT_FRUITGAME) {
    drawEvFruitGameOverlay(now);

  } else if (appMode == MODE_SANPO_EVENT_URCHIN) {
    drawEvUrchinOverlay(now);

  } else if (appMode == MODE_SANPO_EVENT_TRADERQ) {
    drawEvTraderQOverlay(now, BG, ROAD_B);

  } else if (appMode == MODE_SANPO_EVENT_TRADE2) {
    drawEvTrade2Overlay(now, BG);

  } else if (appMode == MODE_SANPO_EVENT_INEKARI) {
    drawEvInekariOverlay(now, BG, ROAD_B);

  } else if (appMode == MODE_SANPO_EVENT_RESULT) {
    // リザルト表示
    drawPet(spr, W / 2, ROAD_B - 16, animF, false, false);

    spr.fillRoundRect(28, 42, 184, 50, 4, BG);
    spr.drawRoundRect(28, 42, 184, 50, 4, TFT_WHITE);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_WHITE, BG);
    spr.drawString("イベント！", 40, 46);

    spr.setTextColor(evResultColor, BG);
    spr.drawString(evResultText, 40, 64);
  }
}
