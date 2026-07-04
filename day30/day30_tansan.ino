// たんさんゲーム: 縦画面切替・描画・ロジック

// -----------------------------------------------------------------------
// 縦画面切替
// -----------------------------------------------------------------------
void enterVerticalMode() {
  if (isVertical) return;
  spr.deleteSprite();
  M5.Display.setRotation(0);
  spr.createSprite(TW, TH_V);
  isVertical = true;
}
void exitVerticalMode() {
  if (!isVertical) return;
  spr.deleteSprite();
  M5.Display.setRotation(1);
  spr.createSprite(W, H);
  isVertical = false;
}

// -----------------------------------------------------------------------
// 缶描画
// -----------------------------------------------------------------------
void drawCan(int16_t cx, int16_t cy, int16_t wobble, uint8_t bubbles, bool capOff) {
  const uint16_t SILVER = 0xCE59;
  const uint16_t DKSILV = 0x9CD3;
  const uint16_t BLUE   = feverMode ? (uint16_t)0xFB9A : (uint16_t)0x02DF;  // フィーバー中はラベルがピンク
  const uint16_t CYAN   = 0x07FF;
  const int16_t  CW = 32, CH = 62;

  int16_t x = cx - CW / 2 + wobble;
  int16_t y = cy - CH / 2;

  spr.fillRect(x + 5, y,     CW - 10, CH,      SILVER);
  spr.fillRect(x + 2, y + 4, CW - 4,  CH - 8,  SILVER);
  spr.fillRect(x,     y + 9, CW,      CH - 18, SILVER);

  const int16_t LY = y + 18, LH = 26;
  spr.fillRect(x, LY, CW, LH, BLUE);

  if (bubbles > 0) {
    uint8_t pct = bubbles > 20 ? 20 : bubbles;
    int16_t fh  = (int16_t)(LH * pct / 20);
    spr.fillRect(x + 1, LY + LH - fh, CW - 2, fh, CYAN);
    for (int i = 0; i < pct / 4 + 1 && i < 5; i++)
      spr.fillCircle(x + 5 + (i * 8) % (CW - 10), LY + LH - 3 - (i * 5) % (fh > 2 ? fh - 1 : 1), 1, TFT_WHITE);
  }

  if (!capOff) {
    spr.fillRect(x + 4, y - 1, CW - 8, 7, DKSILV);
    spr.fillRect(x + 7, y - 4, CW - 14, 5, DKSILV);
    spr.fillRect(cx - 5 + wobble, y - 7, 10, 3, 0x7BEF);
    spr.drawRect(cx - 6 + wobble, y - 8, 12, 4, TFT_BLACK);
  }
  spr.fillRect(x + 4, y + CH - 6, CW - 8, 7, DKSILV);
  spr.fillRect(x + 7, y + CH + 1, CW - 14, 4, DKSILV);
  spr.drawLine(x,        y + 9, x,        y + CH - 9, TFT_BLACK);
  spr.drawLine(x + CW-1, y + 9, x + CW-1, y + CH - 9, TFT_BLACK);
}

// -----------------------------------------------------------------------
// たんさんゲーム描画
// -----------------------------------------------------------------------
void drawTansanCountdown(uint32_t now) {
  const uint16_t BG = 0x000F;
  spr.fillScreen(BG);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xC618, BG);
  int16_t tw = spr.textWidth("たてに もってね！");
  spr.drawString("たてに もってね！", (TW - tw) / 2, 10);

  drawPet(spr, TW / 2, 52, animF, false, false);
  drawCan(TW / 2, 115, 0, 0, false);

  uint32_t rem = (tansanPhaseEnd > now) ? (tansanPhaseEnd - now + 999) / 1000 : 0;
  spr.setFont(&fonts::Font7);
  spr.setTextColor(0xFFE0, BG);
  char nbuf[4];
  snprintf(nbuf, sizeof(nbuf), "%d", (int)rem);
  int16_t nw = spr.textWidth(nbuf);
  spr.drawString(nbuf, (TW - nw) / 2, 165);

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  int16_t sw = spr.textWidth("start in...");
  spr.drawString("start in...", (TW - sw) / 2, 215);
}

void drawTansanShake(uint32_t now) {
  const uint16_t BG = 0x0000;
  spr.fillScreen(BG);

  uint32_t rem  = (tansanPhaseEnd > now) ? tansanPhaseEnd - now : 0;
  uint16_t barC = (rem <= 3000) ? (uint16_t)0xF800 : (uint16_t)0x07E0;
  int16_t  barW = (int16_t)((int32_t)rem * (TW - 4) / 10000);
  spr.fillRect(2, 4, TW - 4, 8, 0x2945);
  if (barW > 0) spr.fillRect(2, 4, barW, 8, barC);
  spr.drawRect(2, 4, TW - 4, 8, 0x4208);

  spr.setFont(&fonts::Font2);
  spr.setTextColor(rem <= 3000 ? (uint16_t)0xF800 : (uint16_t)TFT_WHITE, BG);
  char tbuf[8];
  snprintf(tbuf, sizeof(tbuf), "%d.%d", (int)(rem / 1000), (int)((rem % 1000) / 100));
  spr.drawString(tbuf, 5, 16);

  int16_t ox = (int16_t)(((now / 80) & 1) ? 4 : -4);
  drawPet(spr, TW / 2 + (int16_t)(ox / 2), 58, animF, false, false);
  uint8_t bubs = (uint8_t)(tansanShakeCount < 20 ? tansanShakeCount : 20);
  drawCan(TW / 2, 128, ox, bubs, false);

  spr.setFont(&fonts::Font4);
  spr.setTextColor(0xFFE0, BG);
  char cbuf[8];
  // フィーバー中はこの数値をそのままスコアにする（振った回数×5 + ボタン押下数×3）
  int16_t liveScore = feverMode ? (int16_t)(tansanShakeCount * 5 + tansanButtonCount * 3) : tansanShakeCount;
  snprintf(cbuf, sizeof(cbuf), "%d", liveScore);
  int16_t cw = spr.textWidth(cbuf);
  spr.drawString(cbuf, (TW - cw) / 2, 197);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0x528A, BG);
  const char* hint = feverMode ? "ふって＋Aもおして！" : "ふってふって！！";
  int16_t hw = spr.textWidth(hint);
  spr.drawString(hint, (TW - hw) / 2, 220);

  // フィーバー限定: BtnA押下回数を常時表示（押すたびに加点されるため）
  if (feverMode) {
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x07FF, BG);
    char bbuf[16];
    snprintf(bbuf, sizeof(bbuf), "A: %d", tansanButtonCount);
    int16_t bw = spr.textWidth(bbuf);
    spr.drawString(bbuf, (TW - bw) / 2, 90);
  }
}

void drawTansanOpening(uint32_t now) {
  uint32_t elapsed = now - (tansanPhaseEnd - 1500);
  uint16_t BG = ((elapsed / 120) & 1) ? (uint16_t)0x1082 : (uint16_t)0x0000;
  spr.fillScreen(BG);

  spr.setFont(&fonts::Font6);
  spr.setTextColor(0xFFE0, BG);
  int16_t tw = spr.textWidth("PoN!");
  spr.drawString("PoN!", (TW - tw) / 2, 75);

  drawCan(TW / 2, 185, 0, 20, true);

  if (elapsed > 600) {
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x07FF, BG);
    int16_t sw = spr.textWidth("シュワー！！");
    spr.drawString("シュワー！！", (TW - sw) / 2, 135);
  }
}

void drawTansanResult(uint32_t now) {
  const uint16_t BG    = 0x0000;
  const uint16_t JUICE = 0xFE60;
  const int16_t  CAN_CY  = 195;
  const int16_t  CAN_TOP = CAN_CY - 31;

  spr.fillScreen(BG);

  int16_t maxH    = (int16_t)min((int32_t)gameScore * 5, (int32_t)(TH_V - 70));
  uint32_t elapsed = now - gameOverMs;
  int16_t curH    = (elapsed >= 1500) ? maxH
                                      : (int16_t)((int32_t)maxH * elapsed / 1500);

  if (curH > 0) {
    spr.fillRect(TW / 2 - 8, CAN_TOP - curH, 16, curH, JUICE);
    if ((now / 70) & 1) {
      spr.fillCircle(TW / 2 - 7, CAN_TOP - curH - 4, 2, JUICE);
      spr.fillCircle(TW / 2 + 8, CAN_TOP - curH - 7, 2, JUICE);
      spr.fillCircle(TW / 2,     CAN_TOP - curH - 11, 3, TFT_WHITE);
    }
  }

  drawCan(TW / 2, CAN_CY, 0, 20, true);

  if (elapsed > 2000) {
    int16_t scoreY = max((int16_t)8, (int16_t)(CAN_TOP - curH - 48));

    spr.setFont(&fonts::Font4);
    spr.setTextColor(TFT_WHITE, BG);
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", gameScore);
    int16_t bw = spr.textWidth(buf);
    spr.drawString(buf, (TW - bw) / 2, scoreY);

    spr.setFont(&fonts::Font2);
    int16_t hsForDisplay = feverMode ? tansanHighScoreFever : tansanHighScore;
    if (gameScore > 0 && gameScore >= hsForDisplay) {
      spr.setTextColor(0xFFE0, BG);
      int16_t nw = spr.textWidth("NEW BEST!");
      spr.drawString("NEW BEST!", (TW - nw) / 2, scoreY + 22);
    } else {
      spr.setTextColor(0x528A, BG);
      char hbuf[20];
      snprintf(hbuf, sizeof(hbuf), "Best: %d", hsForDisplay);
      int16_t hw = spr.textWidth(hbuf);
      spr.drawString(hbuf, (TW - hw) / 2, scoreY + 22);
    }

    // 新トロフィー
    if (newTrophyEarned > 0) {
      uint16_t tcolors[] = { 0, 0xC440, 0xC618, 0xFFE0 };
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(tcolors[newTrophyEarned], BG);
      int16_t msgW   = (int16_t)spr.textWidth("トロフィーかくとく！");
      int16_t startX = (TW - (12 + msgW)) / 2;
      drawTrophy(startX, scoreY + 39, tcolors[newTrophyEarned], true);
      spr.drawString("トロフィーかくとく！", startX + 12, scoreY + 38);
    }

    spr.setTextColor(0x528A, BG);
    int16_t hintW = spr.textWidth("A:back  B:retry");
    spr.drawString("A:back  B:retry", (TW - hintW) / 2, TH_V - 12);
  }
}

void drawTansanScreen(uint32_t now) {
  switch (tansanPhase) {
    case TANSAN_COUNTDOWN: drawTansanCountdown(now); break;
    case TANSAN_SHAKE:     drawTansanShake(now);     break;
    case TANSAN_OPENING:   drawTansanOpening(now);   break;
    case TANSAN_RESULT:    drawTansanResult(now);     break;
    default: break;
  }
}

// -----------------------------------------------------------------------
// たんさんゲームロジック
// -----------------------------------------------------------------------
void startTansan(uint32_t now) {
  tansanPhase       = TANSAN_COUNTDOWN;
  tansanShakeCount  = 0;
  tansanButtonCount = 0;
  tansanPhaseEnd    = now + 5000;
  gameRunning       = true;
  gameOver          = false;
  gameScore         = 0;
  warned3 = warned2 = warned1 = false;
  shakeRising      = false;
  shakeDebounceMs  = 0;
  beepPlay(BEEP_SELECT, 1, now);
}

void checkShake(uint32_t now) {
  if (now < shakeDebounceMs) return;
  float ax, ay, az;
  M5.Imu.getAccel(&ax, &ay, &az);
  float mag2 = ax * ax + ay * ay + az * az;
  float onTh      = feverMode ? 2.2f : 4.0f;
  float offTh     = feverMode ? 2.0f : 1.8f;
  uint32_t debounceMs = feverMode ? 80 : 150;
  if (!shakeRising && mag2 > onTh) {
    tansanShakeCount++;
    shakeRising     = true;
    shakeDebounceMs = now + debounceMs;
    beepPlay(BEEP_SHAKE, 1, now);
  } else if (mag2 < offTh) {
    shakeRising = false;
  }
}

void updateTansan(uint32_t now) {
  if (!gameRunning && !gameOver) return;
  if (tansanPhase == TANSAN_COUNTDOWN) {
    if (now >= tansanPhaseEnd) {
      tansanPhase    = TANSAN_SHAKE;
      tansanPhaseEnd = now + 10000;
      beepPlay(BEEP_OPEN, 4, now);
    }
  } else if (tansanPhase == TANSAN_SHAKE) {
    checkShake(now);
    uint32_t rem = (tansanPhaseEnd > now) ? tansanPhaseEnd - now : 0;
    if (!warned3 && rem <= 3000) { warned3 = true; beepPlay(BEEP_WARN,    1, now); }
    if (!warned2 && rem <= 2000) { warned2 = true; beepPlay(BEEP_WARN,    1, now); }
    if (!warned1 && rem <= 1000) { warned1 = true; beepPlay(BEEP_WARN_HI, 1, now); }
    if (now >= tansanPhaseEnd) {
      tansanPhase    = TANSAN_OPENING;
      tansanPhaseEnd = now + 1500;
      beepPlay(BEEP_OPEN, 4, now);
    }
  } else if (tansanPhase == TANSAN_OPENING) {
    if (now >= tansanPhaseEnd) {
      tansanPhase = TANSAN_RESULT;
      gameRunning = false;
      gameOver    = true;
      gameOverMs  = now;
      // フィーバー中は「振った回数×5 + ボタン押下数×3」、通常は振った回数のみ
      gameScore   = feverMode ? (int16_t)(tansanShakeCount * 5 + tansanButtonCount * 3) : tansanShakeCount;
      if (feverMode) { if (gameScore > tansanHighScoreFever) tansanHighScoreFever = gameScore; }
      else           { if (gameScore > tansanHighScore)      tansanHighScore      = gameScore; }
      awardGameResult(gameScore, 1);
    }
  }
}
