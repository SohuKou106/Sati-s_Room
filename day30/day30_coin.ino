// コインあつめゲーム: 描画・更新

// -----------------------------------------------------------------------
// ゲーム画面
// -----------------------------------------------------------------------
void drawGameScreen(uint32_t now) {
  const uint16_t BG = 0x0000;  // 漆黒の夜空
  spr.fillRect(0, 0, W, H, BG);

  // ---- 星空（フィーバー中は星雲つきの豪華な夜空に） ----
  drawStarrySky(0xCAFE1234u, 0xBEEF5678u, W, H);

  // HUD（スコア・残り時間）
  spr.setFont(&fonts::Font2);
  spr.setTextColor(TFT_WHITE, BG);
  char hud[26];
  uint32_t rem = (gameEndMs > now) ? (gameEndMs - now + 999) / 1000 : 0;
  if (feverMode) snprintf(hud, sizeof(hud), "%d pt(+%d)  %d s", gameScore, coinFeverStreak + 1, (int)rem);
  else           snprintf(hud, sizeof(hud), "%d pt   %d s", gameScore, (int)rem);
  spr.drawString(hud, W - 100, 3);

  for (int i = 0; i < 4; i++) {
    bool     active = (i == playerPos);
    uint16_t lc     = active ? 0x2945 : 0x1082;
    spr.fillRect(LANE_X[i] - 28, H - 10, 56, 9, lc);
    if (active) spr.drawRect(LANE_X[i] - 28, H - 10, 56, 9, 0x528A);
  }

  if (coinVisible) {
    uint32_t rem = (coinExpire > now) ? (coinExpire - now) : 0;
    if (rem > 400 || (now / 150) & 1) {
      // フィーバー中は連続ボーナスが増えるほど黄→赤に変化
      uint16_t coinColor = 0xFFE0;
      if (feverMode) {
        int16_t streak = min((int16_t)coinFeverStreak, (int16_t)12);
        uint8_t g = (uint8_t)(63 - 63 * streak / 12);  // 63(黄)→0(赤)
        coinColor = (uint16_t)((31 << 11) | (g << 5));
      }
      spr.fillCircle(LANE_X[coinLane], coinY, 7, coinColor);
      spr.drawCircle(LANE_X[coinLane], coinY, 7, TFT_BLACK);
      spr.fillCircle(LANE_X[coinLane] - 2, coinY - 2, 2, TFT_WHITE);
    }
  }

  drawPet(spr, LANE_X[playerPos], PLAYER_Y, animF, false, false);
}

void drawGameOverOverlay() {
  const uint16_t BG = 0x0010;
  bool hasTrophy = (newTrophyEarned > 0);
  int16_t boxH = hasTrophy ? 64 : 48;
  spr.fillRect(28, 42, 184, boxH, BG);
  spr.drawRect(28, 42, 184, boxH, 0xFFE0);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, BG);
  char buf[24];
  snprintf(buf, sizeof(buf), "スコア: %d てん！", gameScore);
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

// -----------------------------------------------------------------------
// ゲーム更新
// -----------------------------------------------------------------------
void updateGame(uint32_t now) {
  if (!gameRunning || gameOver || activeGame != 0) return;
  if (now >= gameEndMs) {
    gameRunning = false;
    gameOver    = true;
    gameOverMs  = now;
    coinVisible = false;
    if (feverMode) { if (gameScore > highScoreFever) highScoreFever = gameScore; }
    else           { if (gameScore > highScore)      highScore      = gameScore; }
    awardGameResult(gameScore, 0);
    beepPlay(BEEP_GAMEOVER, 2, now);
    return;
  }
  if (!coinVisible || now >= coinExpire) spawnCoin(now);
}
