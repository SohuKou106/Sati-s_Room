// Day30: ずかんコンプリートで現れる「？？？」ひみつスポットのエンディング演出
// secretPhase: 0=暗闇を歩く 1=！ 2=洞窟が明るくなる 3=ジャンプして喜ぶ 4=クリア画面

// RGB565の色を黒(0)とのリニア補間で暗くする（t=0で黒、t=1で元の色）
uint16_t lerpColor565(uint16_t c, float t) {
  if (t <= 0.0f) return TFT_BLACK;
  if (t >= 1.0f) return c;
  uint8_t r = (uint8_t)(((c >> 11) & 0x1F) * t);
  uint8_t g = (uint8_t)(((c >> 5)  & 0x3F) * t);
  uint8_t b = (uint8_t)(( c        & 0x1F) * t);
  return (uint16_t)((r << 11) | (g << 5) | b);
}

// ペットの上に「！」吹き出し（さんぽイベント開始の演出と同じ見た目）
void drawSecretAlertBubble(int16_t px, int16_t py) {
  spr.fillRoundRect(px - 12, py - 44, 24, 24, 3, 0xFFE0);
  spr.drawRoundRect(px - 12, py - 44, 24, 24, 3, TFT_BLACK);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_BLACK, 0xFFE0);
  spr.drawString("！", px - 6, py - 41);
  spr.fillTriangle(px - 4, py - 22, px + 4, py - 22, px, py - 16, 0xFFE0);
  spr.drawLine(px - 4, py - 22, px, py - 16, TFT_BLACK);
  spr.drawLine(px + 4, py - 22, px, py - 16, TFT_BLACK);
}

// コインの山を描く（cx0を左上基準に3列で積む）
void drawCoinPile(int16_t x0, int16_t floorY, int count, uint16_t cA, uint16_t cB, uint16_t edge) {
  for (int i = 0; i < count; i++) {
    int16_t cx = (int16_t)(x0 + (i % 3) * 8);
    int16_t cy = (int16_t)(floorY - 4 - (i / 3) * 6);
    spr.fillCircle(cx, cy, 4, (i % 2 == 0) ? cA : cB);
    spr.drawCircle(cx, cy, 4, edge);
  }
}

// 洞窟＋金銀財宝の背景（t=0で真っ暗、t=1で完全に明るい）
void drawCaveScene(float t) {
  const int16_t FLOOR_Y = 100;
  uint16_t cWall    = lerpColor565(0x39C7, t);
  uint16_t cWallD   = lerpColor565(0x2104, t);
  uint16_t cFloor   = lerpColor565(0x5A49, t);
  uint16_t cGold    = lerpColor565(0xFFE0, t);
  uint16_t cGoldD   = lerpColor565(0xFD20, t);
  uint16_t cSilver  = lerpColor565(0xC618, t);
  uint16_t cSilverD = lerpColor565(0x8410, t);
  uint16_t cGem1    = lerpColor565(0x07FF, t);
  uint16_t cGem2    = lerpColor565(0xF81F, t);
  uint16_t cGem3    = lerpColor565(0xFD20, t);
  uint16_t cGem4    = lerpColor565(0x07E0, t);
  uint16_t cChest   = lerpColor565(0x8400, t);
  uint16_t cChestD  = lerpColor565(0x4A00, t);

  spr.fillRect(0, 0, W, FLOOR_Y, cWall);
  spr.fillRect(0, FLOOR_Y, W, H - FLOOR_Y, cFloor);

  // 鍾乳石（天井から垂れ下がる）
  spr.fillTriangle(20, 0, 32, 0, 26, 18, cWallD);
  spr.fillTriangle(70, 0, 80, 0, 75, 14, cWallD);
  spr.fillTriangle(160, 0, 172, 0, 166, 20, cWallD);
  spr.fillTriangle(205, 0, 216, 0, 210, 16, cWallD);

  // 金貨の山（左に2つ）
  drawCoinPile(42, FLOOR_Y, 9, cGold, cGoldD, cWallD);
  drawCoinPile(58, FLOOR_Y, 6, cGold, cGoldD, cWallD);

  // 宝箱（中央奥）
  spr.fillRoundRect(100, FLOOR_Y - 22, 24, 9, 3, cChest);
  spr.drawRoundRect(100, FLOOR_Y - 22, 24, 9, 3, cChestD);
  spr.fillRect(100, FLOOR_Y - 16, 24, 14, cChest);
  spr.drawRect(100, FLOOR_Y - 16, 24, 14, cChestD);
  spr.fillCircle(112, (int16_t)(FLOOR_Y - 16), 2, cGem1);

  // 銀貨の山（右に2つ）
  drawCoinPile(176, FLOOR_Y, 9, cSilver, cSilverD, cWallD);
  drawCoinPile(192, FLOOR_Y, 6, cSilver, cSilverD, cWallD);

  // 散らばった宝石（色とりどり）
  spr.fillCircle(75,  (int16_t)(FLOOR_Y - 6),  3, cGem1);
  spr.fillCircle(160, (int16_t)(FLOOR_Y - 8),  3, cGem2);
  spr.fillCircle(90,  (int16_t)(FLOOR_Y - 10), 3, cGem3);
  spr.fillCircle(145, (int16_t)(FLOOR_Y - 6),  3, cGem4);
  spr.fillCircle(130, (int16_t)(FLOOR_Y - 12), 3, cGem2);
}

// ゲームクリア画面（クリア！の文字＋星の装飾＋お礼メッセージ）
void drawSecretClearScreen() {
  spr.fillSprite(TFT_BLACK);

  drawStarIcon(20,  20,  5, 0xFFE0);
  drawStarIcon(220, 20,  5, 0xFFE0);
  drawStarIcon(20,  118, 5, 0xFFE0);
  drawStarIcon(220, 118, 5, 0xFFE0);

  spr.fillRoundRect(16, 24, 208, 86, 5, TFT_BLACK);
  spr.drawRoundRect(16, 24, 208, 86, 5, 0xFFE0);
  spr.drawRoundRect(18, 26, 204, 82, 4, 0xFFE0);

  spr.setFont(&fonts::efontJA_12);
  const char* title = "ゲームクリア！";
  int16_t tw = (int16_t)spr.textWidth(title);
  int16_t tx = (int16_t)((W - tw) / 2);
  spr.setTextColor(TFT_BLACK, TFT_BLACK);
  spr.drawString(title, (int16_t)(tx + 1), 35);
  spr.setTextColor(0xFFE0, TFT_BLACK);
  spr.drawString(title, tx, 34);

  const char* sub  = "ここまで あそんでくれて";
  const char* sub2 = "ありがとう！";
  spr.setTextColor(TFT_WHITE, TFT_BLACK);
  int16_t sw  = (int16_t)spr.textWidth(sub);
  int16_t sw2 = (int16_t)spr.textWidth(sub2);
  spr.drawString(sub,  (int16_t)((W - sw)  / 2), 64);
  spr.drawString(sub2, (int16_t)((W - sw2) / 2), 86);
}

// 演出全体のディスパッチ（redraw()から呼ばれる）
void drawSecretEndingScreen(uint32_t now) {
  const int16_t PX = 120, PY = 95;
  uint32_t elapsed = now - secretPhaseStart;

  if (secretPhase == 0) {
    // 暗闇の中を歩く（サティは常に中央）
    spr.fillSprite(TFT_BLACK);
    drawPet(spr, PX, PY, animF, false, false);

  } else if (secretPhase == 1) {
    // ！（さんぽイベント開始と同じ吹き出し）
    spr.fillSprite(TFT_BLACK);
    drawPet(spr, PX, PY, animF, false, false);
    drawSecretAlertBubble(PX, PY);

  } else if (secretPhase == 2) {
    // 周囲がちょっとずつ明るくなり、洞窟と金銀財宝が見えてくる
    float t = (float)elapsed / 2500.0f;
    if (t > 1.0f) t = 1.0f;
    drawCaveScene(t);
    drawPet(spr, PX, PY, animF, false, false);

  } else if (secretPhase == 3) {
    // ジャンプして喜ぶ
    drawCaveScene(1.0f);
    float jt = (float)(elapsed % 600) / 600.0f;
    float bounce = fabsf(sinf(jt * 3.14159265f)) * 16.0f;
    int16_t py = (int16_t)(PY - (int16_t)bounce);
    drawPet(spr, PX, py, animF, false, false);
    drawBubbleBox(spr, PX, py, "ヤッター！");

  } else {
    // ゲームクリア画面
    drawSecretClearScreen();
  }
}

// -----------------------------------------------------------------------
// 2回目以降：洞窟フリーローム（出口／宝箱を選んで移動）
// -----------------------------------------------------------------------
void drawSecretCaveExit(int16_t x, int16_t y, bool focused) {
  spr.fillRoundRect(x, y, 26, 45, 4, 0x0841);
  spr.drawRoundRect(x, y, 26, 45, 4, 0x4A49);
  spr.fillRoundRect(x + 4, y + 4, 18, 37, 3, TFT_BLACK);
  if (focused) {
    uint16_t hc = (animF & 1) ? (uint16_t)0xFFE0 : (uint16_t)0xFB20;
    spr.drawRoundRect((int16_t)(x - 2), (int16_t)(y - 2), 30, 49, 5, hc);
    spr.drawRoundRect((int16_t)(x - 3), (int16_t)(y - 3), 32, 51, 5, hc);
  }
}

void drawSecretCaveChestFocus(int16_t floorY) {
  uint16_t hc = (animF & 1) ? (uint16_t)0xFFE0 : (uint16_t)0xFB20;
  spr.drawRoundRect(97, (int16_t)(floorY - 25), 30, 28, 4, hc);
  spr.drawRoundRect(96, (int16_t)(floorY - 26), 32, 30, 4, hc);
}

void drawSecretCaveScreen(uint32_t now) {
  const int16_t FLOOR_Y = 100;
  drawCaveScene(1.0f);

  drawSecretCaveExit(8, 50, secretCaveFocus == 0);
  if (secretCaveFocus == 1) drawSecretCaveChestFocus(FLOOR_Y);

  drawPet(spr, (int16_t)petFX, (int16_t)petFY, animF, false, petMode == IDLING);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, TFT_BLACK);
  const char* label = (secretCaveFocus == 0) ? "でぐち" : "たからばこ";
  spr.drawString(label, 6, H - 14);
}
