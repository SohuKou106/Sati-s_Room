// UI描画: メニューバー・ゲーム選択画面・設定画面・全体描画

// -----------------------------------------------------------------------
// タブアイコン描画ヘルパー（cx,cy = アイコン中心）
// -----------------------------------------------------------------------
void drawTabIcon(int idx, int16_t cx, int16_t cy, uint16_t fg, uint16_t bg) {
  switch (idx) {
    case 0: // コントローラー（あそぶ）
      spr.fillRoundRect(cx-6, cy-3, 12, 7, 1, fg);
      spr.fillRect(cx-5, cy-4, 2, 2, fg);           // 左グリップ
      spr.fillRect(cx+3, cy-4, 2, 2, fg);           // 右グリップ
      spr.drawFastHLine(cx-5, cy,   3, bg);          // 十字H
      spr.drawFastVLine(cx-4, cy-1, 3, bg);          // 十字V
      spr.drawPixel(cx+2, cy-1, bg);                 // ボタン×4
      spr.drawPixel(cx+4, cy-1, bg);
      spr.drawPixel(cx+2, cy+1, bg);
      spr.drawPixel(cx+4, cy+1, bg);
      break;

    case 1: // 靴（さんぽ）
      spr.fillRoundRect(cx-5, cy-3, 9, 5, 1, fg);   // アッパー
      spr.fillRect(cx+3,  cy-1, 3, 4, fg);           // つま先
      spr.fillRect(cx-5,  cy+1, 11, 2, fg);          // ソール
      spr.drawPixel(cx-3, cy-1, bg);                  // 靴紐
      spr.drawPixel(cx-1, cy-1, bg);
      spr.drawPixel(cx+1, cy-1, bg);
      break;

    case 2: // コイン（おみせ）
      spr.fillCircle(cx, cy, 4, fg);                  // コイン本体
      // ¥マーク（V字上部＋縦棒＋横棒×2）
      spr.drawPixel(cx-2, cy-3, bg);
      spr.drawPixel(cx+2, cy-3, bg);
      spr.drawPixel(cx-1, cy-2, bg);
      spr.drawPixel(cx+1, cy-2, bg);
      spr.drawFastVLine(cx, cy-1, 4, bg);
      spr.drawFastHLine(cx-2, cy,   5, bg);
      spr.drawFastHLine(cx-2, cy+2, 5, bg);
      break;

    case 3: // Tシャツ（きがえ）
      spr.fillRect(cx-7, cy-4, 4, 4, fg);            // 左袖
      spr.fillRect(cx+3, cy-4, 4, 4, fg);            // 右袖
      spr.fillRect(cx-4, cy-4, 8, 8, fg);            // 身頃
      spr.fillRoundRect(cx-2, cy-5, 4, 4, 1, bg);    // 襟
      break;

    case 4: // ソファ（かぐ）
      spr.fillRect(cx-6, cy,   12, 5, fg);            // 座面
      spr.fillRect(cx-6, cy-4,  3, 7, fg);            // 左アーム
      spr.fillRect(cx+3, cy-4,  3, 7, fg);            // 右アーム
      spr.fillRect(cx-5, cy-3,  10, 3, fg);           // 背もたれ
      spr.drawPixel(cx-5, cy+5, fg);                  // 左脚
      spr.drawPixel(cx+4, cy+5, fg);                  // 右脚
      spr.fillRect(cx-4, cy+1, 8, 2, bg);             // クッション溝
      break;

    case 5: // 宝箱（そうこ）
      spr.fillRect(cx-5, cy,   11, 5, fg);           // 下部
      spr.fillRect(cx-5, cy-5, 11, 5, fg);           // 蓋
      spr.drawRect(cx-5, cy-5, 11, 10, TFT_BLACK);   // 輪郭
      spr.drawFastHLine(cx-5, cy, 11, TFT_BLACK);    // 蓋と本体の境
      spr.fillRect(cx-1, cy-1, 3, 3, 0xFFE0);        // 金の錠前
      spr.drawRect(cx-1, cy-1, 3, 3, TFT_BLACK);
      break;

    case 6: // 本（ずかん）
      spr.fillRect(cx-6, cy-5, 12, 10, fg);
      spr.fillRect(cx-6, cy-5,  2, 10, bg);           // 背表紙（くぼみ）
      spr.drawFastHLine(cx-3, cy-2, 7, bg);           // ページ線1
      spr.drawFastHLine(cx-3, cy,   7, bg);           // ページ線2
      spr.drawFastHLine(cx-3, cy+2, 7, bg);           // ページ線3
      break;

    case 7: // 歯車（せってい）
      spr.fillCircle(cx, cy, 3, fg);
      spr.fillCircle(cx, cy, 1, bg);                  // 中心穴
      spr.fillRect(cx-1, cy-5, 2, 2, fg);             // 上歯
      spr.fillRect(cx-1, cy+3, 2, 2, fg);             // 下歯
      spr.fillRect(cx-5, cy-1, 2, 2, fg);             // 左歯
      spr.fillRect(cx+3, cy-1, 2, 2, fg);             // 右歯
      break;

  }
}

// -----------------------------------------------------------------------
// メニューバー
//   アクティブ画面: 左端にアイコン+画面名タブ、右端に残高（せってい除く）
//   待機/ホーム:   全6タブをアイコンで表示
// -----------------------------------------------------------------------
void drawMenuBar() {
  const uint16_t BG    = 0x2945;
  const int16_t  TAB_W = W / 8;   // 30px
  spr.fillRect(0, 0, W, MENU_H, BG);

  // --- アクティブ画面の判定 ---
  int8_t       scIdx  = -1;   // アイコンindex（0-5）、-1=非アクティブ
  const char*  scName = nullptr;
  bool         scWall = false;

  if      (appMode == MODE_SELECT)     { scIdx=0; scName="ゲーム";   scWall=true;  }
  else if (appMode == MODE_SANPO_PREP || appMode == MODE_SANPO_MAP) { scIdx=1; scName="さんぽ"; scWall=true; }
  else if (appMode == MODE_SHOP || appMode == MODE_SHOP_TOP || appMode == MODE_SHOP_SUB)
                                        { scIdx=2; scName="おみせ";   scWall=true;  }
  else if (appMode == MODE_KIGAE)      { scIdx=3; scName="きがえ";   scWall=true;  }
  else if (appMode == MODE_STORAGE || appMode == MODE_STORAGE_SEED || appMode == MODE_STORAGE_FRUIT) { scIdx=5; scName="そうこ";   scWall=true;  }
  else if (appMode == MODE_ZUKAN || appMode == MODE_ZUKAN_TREASURE || appMode == MODE_ZUKAN_MAP || appMode == MODE_ZUKAN_DETAIL ||
           appMode == MODE_ZUKAN_SEED || appMode == MODE_ZUKAN_FRUIT ||
           appMode == MODE_ZUKAN_KIGAE || appMode == MODE_ZUKAN_KIGAE_LIST ||
           appMode == MODE_ZUKAN_FURN || appMode == MODE_ZUKAN_FURN_LIST ||
           appMode == MODE_ZUKAN_TROPHY)
                                        { scIdx=6; scName="ずかん";   scWall=true;  }
  else if (appMode == MODE_SETTINGS)   { scIdx=7; scName="せってい"; scWall=false; }

  if (scIdx >= 0) {
    // アイコン+名前タブ（白ハイライト）
    spr.setFont(&fonts::efontJA_12);
    int16_t nameW = (int16_t)spr.textWidth(scName);
    int16_t tabW  = MENU_H + nameW + 6;
    spr.fillRect(1, 1, tabW, MENU_H - 2, TFT_WHITE);
    drawTabIcon(scIdx, 1 + MENU_H / 2, MENU_H / 2, TFT_BLACK, TFT_WHITE);
    spr.setTextColor(TFT_BLACK, TFT_WHITE);
    spr.drawString(scName, 1 + MENU_H + 2, 1);
    // 残高（せってい以外）
    if (scWall) {
      char wbuf[14]; snprintf(wbuf, sizeof(wbuf), "¥%ld", (long)wallet);
      int16_t ww = (int16_t)spr.textWidth(wbuf);
      spr.setTextColor(0xFFE0, BG);
      spr.drawString(wbuf, W - ww - 4, 1);

      // フィーバーモードトグル（おかね表記の左隣、ゲーム選択画面のみ）
      // チケット所有数も併記して確認できるようにする
      // ※efontJA_12は"()"の幅見積もりが不正確で見切れるため、数字部分はFont2で別描画する
      if (appMode == MODE_SELECT && feverUnlocked) {
        const char* flabel = "フィーバー";
        char ticketBuf[8]; snprintf(ticketBuf, sizeof(ticketBuf), " x%d", feverTickets);
        spr.setFont(&fonts::efontJA_12);
        int16_t flabelW = (int16_t)spr.textWidth(flabel);
        spr.setFont(&fonts::Font2);
        int16_t ticketW = (int16_t)spr.textWidth(ticketBuf);
        int16_t fw = flabelW + ticketW;
        bool feverSel = (selectCursor == NUM_GAMES);
        int16_t fx = W - ww - 4 - fw - 6;
        uint16_t fg = feverSel ? TFT_BLACK : (feverMode ? 0xFFE0 : 0x528A);
        uint16_t fbg = feverSel ? TFT_WHITE : BG;
        if (feverSel) spr.fillRect(fx - 2, 1, fw + 4, MENU_H - 2, TFT_WHITE);
        spr.setFont(&fonts::efontJA_12);
        spr.setTextColor(fg, fbg);
        spr.drawString(flabel, fx, 1);
        spr.setFont(&fonts::Font2);
        spr.setTextColor(fg, fbg);
        spr.drawString(ticketBuf, fx + flabelW, 1);
      }
    }
    return;
  }

  // --- 待機・ホーム: 全6タブアイコン表示 ---
  bool active[] = { appMode == MODE_GAME  || appMode == MODE_SELECT,
                    appMode == MODE_SANPO || appMode == MODE_SANPO_IDLE || appMode == MODE_SANPO_PREP || appMode == MODE_SANPO_MAP,
                    appMode == MODE_SHOP  || appMode == MODE_SHOP_IDLE || appMode == MODE_SHOP_TOP || appMode == MODE_SHOP_SUB,
                    appMode == MODE_KIGAE || appMode == MODE_KIGAE_IDLE || appMode == MODE_KIGAE_COLOR || appMode == MODE_KIGAE_HAT || appMode == MODE_KIGAE_BODY || appMode == MODE_KIGAE_OMAMORI,
                    appMode == MODE_FURN     || appMode == MODE_FURN_IDLE || appMode == MODE_FURN_CAT,
                    appMode == MODE_STORAGE  || appMode == MODE_STORAGE_IDLE || appMode == MODE_STORAGE_SEED || appMode == MODE_STORAGE_FRUIT,
                    appMode == MODE_ZUKAN    || appMode == MODE_ZUKAN_IDLE || appMode == MODE_ZUKAN_TREASURE ||
                    appMode == MODE_ZUKAN_MAP || appMode == MODE_ZUKAN_DETAIL ||
                    appMode == MODE_ZUKAN_SEED || appMode == MODE_ZUKAN_FRUIT ||
                    appMode == MODE_ZUKAN_KIGAE || appMode == MODE_ZUKAN_KIGAE_LIST ||
                    appMode == MODE_ZUKAN_FURN || appMode == MODE_ZUKAN_FURN_LIST ||
                    appMode == MODE_ZUKAN_TROPHY,
                    appMode == MODE_SETTINGS || appMode == MODE_SETTINGS_IDLE };

  for (int i = 0; i < 8; i++) {
    int16_t  tx    = (int16_t)(i * TAB_W);
    uint16_t tabBg = active[i] ? TFT_WHITE : 0x4208;
    uint16_t tabFg = active[i] ? TFT_BLACK : 0xC618;
    spr.fillRect(tx, 1, TAB_W - 1, MENU_H - 2, tabBg);
    drawTabIcon(i, tx + TAB_W / 2, MENU_H / 2, tabFg, tabBg);
  }
}

// -----------------------------------------------------------------------
// ★アイコン（フィーバーモード中のゲーム名の頭に付ける）
// -----------------------------------------------------------------------
void drawStarIcon(int16_t cx, int16_t cy, int16_t r, uint16_t color) {
  spr.drawLine(cx,     cy - r, cx,     cy + r, color);
  spr.drawLine(cx - r, cy,     cx + r, cy,     color);
  spr.drawLine(cx - r / 2, cy - r / 2, cx + r / 2, cy + r / 2, color);
  spr.drawLine(cx - r / 2, cy + r / 2, cx + r / 2, cy - r / 2, color);
  spr.fillCircle(cx, cy, 1, color);
}

// -----------------------------------------------------------------------
// ゲーム選択画面
// -----------------------------------------------------------------------
void drawSelectScreen() {
  // フィーバーモード解放直後、この画面に来た最初の1回だけ通知オーバーレイを表示する
  if (feverUnlockMsgPending) {
    feverUnlockMsgPending = false;
    feverUnlockMsgEnd     = millis() + 3000;
    saveProgress();
  }

  const uint16_t BG_NORMAL  = 0x000F;
  const uint16_t BG_FEVER   = 0xFD18;  // 淡いピンク（やや濃め）
  const uint16_t SEL_NORMAL = 0x2945;
  const uint16_t SEL_FEVER  = 0xFB9A;  // 選択中はやや濃いピンク
  const uint16_t BG    = feverMode ? BG_FEVER  : BG_NORMAL;
  const uint16_t SELBG = feverMode ? SEL_FEVER : SEL_NORMAL;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  for (int i = 0; i < NUM_GAMES; i++) {
    int16_t iy  = MENU_H + 3 + i * 29;
    bool    sel = (i == selectCursor);
    if (sel) spr.fillRect(4, iy - 2, W - 8, 28, SELBG);
    spr.setFont(&fonts::efontJA_12);
    uint16_t nameColor = feverMode ? TFT_BLACK : (sel ? TFT_WHITE : 0xC618);
    spr.setTextColor(nameColor, sel ? SELBG : BG);
    spr.drawString(sel ? "> " : "  ", 8, iy);
    int16_t nameX = 24;
    if (feverMode) {
      drawStarIcon(nameX + 4, iy + 6, 4, 0xFFE0);
      nameX += 12;
    }
    spr.drawString(GAME_NAMES[i], nameX, iy);
    spr.setFont(&fonts::Font2);
    uint16_t scoreColor = feverMode ? (uint16_t)(sel ? TFT_BLACK : 0x4208) : (uint16_t)(sel ? 0xFFE0 : 0x528A);
    spr.setTextColor(scoreColor, sel ? SELBG : BG);
    char hsBuf[20];
    int16_t hs = feverMode
      ? ((i == 0) ? highScoreFever : (i == 1) ? tansanHighScoreFever : (i == 2) ? harvestHighScoreFever : ohanaHighScoreFever)
      : ((i == 0) ? highScore      : (i == 1) ? tansanHighScore      : (i == 2) ? harvestHighScore      : ohanaHighScore);
    snprintf(hsBuf, sizeof(hsBuf), "  Best: %d pt", hs);
    spr.drawString(hsBuf, 24, iy + 14);

    // ゲームごとのトロフィー（行の右端、フィーバー中はフィーバー専用トロフィーを表示）
    bool tb = feverMode ? trophyBronzeFever[i] : trophyBronze[i];
    bool ts = feverMode ? trophySilverFever[i] : trophySilver[i];
    bool tg = feverMode ? trophyGoldFever[i]   : trophyGold[i];
    drawTrophy(W - 40, iy + 4, 0xC440, tb);
    drawTrophy(W - 27, iy + 4, 0xC618, ts);
    drawTrophy(W - 14, iy + 4, 0xFFE0, tg);
  }

  // フィーバーモード解放通知オーバーレイ（表示開始から3秒間）
  if (millis() < feverUnlockMsgEnd) {
    const uint16_t obg = 0x0010;
    spr.fillRect(20, 50, 200, 36, obg);
    spr.drawRect(20, 50, 200, 36, 0xFFE0);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0xFFE0, obg);
    const char* msg1 = "フィーバーモード";
    const char* msg2 = "かいほう！";
    int16_t w1 = (int16_t)spr.textWidth(msg1);
    int16_t w2 = (int16_t)spr.textWidth(msg2);
    spr.drawString(msg1, (W - w1) / 2, 56);
    spr.drawString(msg2, (W - w2) / 2, 71);
  }
}

// -----------------------------------------------------------------------
// 設定画面
// -----------------------------------------------------------------------
void drawSettingsScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  const char* rowLabels[] = { "音量", "明るさ", "データリセット" };
  const int16_t ROW_Y[]   = { MENU_H + 6, MENU_H + 31, MENU_H + 56 };
  const int16_t ROW_H     = 22;

  const char* volOpts[]  = { "大", "小", "なし" };
  const int16_t VOL_X[]  = { 90, 112, 134 };
  const int16_t VOL_W[]  = { 16, 16, 28 };

  const char* briOpts[]  = { "明", "中", "暗" };
  const int16_t BRI_W    = 16;

  for (int i = 0; i < 3; i++) {
    int16_t  iy  = ROW_Y[i];
    bool     sel = (i == settingsCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy - 1, W - 8, ROW_H, rbg);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(rowLabels[i], 10, iy + 2);

    if (i == 0) {
      for (int v = 0; v < 3; v++) {
        bool cur = (v == (int)volLevel);
        if (cur) spr.drawRect(VOL_X[v] - 2, iy - 1, VOL_W[v], ROW_H, 0xFFE0);
        spr.setTextColor(cur ? (uint16_t)0xFFE0 : (sel ? (uint16_t)0xC618 : (uint16_t)0x528A), rbg);
        spr.drawString(volOpts[v], VOL_X[v], iy + 2);
      }
    } else if (i == 1) {
      for (int v = 0; v < 3; v++) {
        bool cur = (v == (int)brightLevel);
        if (cur) spr.drawRect(VOL_X[v] - 2, iy - 1, BRI_W, ROW_H, 0xFFE0);
        spr.setTextColor(cur ? (uint16_t)0xFFE0 : (sel ? (uint16_t)0xC618 : (uint16_t)0x528A), rbg);
        spr.drawString(briOpts[v], VOL_X[v], iy + 2);
      }
    } else {
      spr.setFont(&fonts::Font2);
      if (resetConfirm && sel) {
        spr.setTextColor(0xF800, rbg);
        spr.drawString("A:YES(reset)  B:cancel", 100, iy + 5);
      } else {
        spr.setTextColor(sel ? (uint16_t)0xFC00 : (uint16_t)0x528A, rbg);
        spr.drawString("A:reset", 168, iy + 5);
      }
    }
  }

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  spr.drawString("B:select  A:change  hold B:back", 5, H - 12);
}

// -----------------------------------------------------------------------
// ショップ：店内共通の壁・床・キャラ（リスト部分の下に敷く）
// -----------------------------------------------------------------------
void drawShopRoomDecor() {
  const uint16_t BG_FLOOR = 0xAEFC;
  const uint16_t BG_WALL  = 0x9659;
  const int16_t  WALL_Y = 99;
  const int16_t  FLR_Y  = 125;

  spr.fillRect(0, WALL_Y, W, FLR_Y - WALL_Y, BG_WALL);
  spr.fillRect(0, FLR_Y, W, H - FLR_Y, BG_FLOOR);
  spr.drawFastHLine(0, FLR_Y, W, 0x7BEF);

  drawShopPet(148, FLR_Y, animF);
  drawCashRegister(181, FLR_Y);
  drawShopKeeper(214, FLR_Y, animF);
}

// -----------------------------------------------------------------------
// ショップ：トップ階層（きがえ／かぐ／そのた）
// -----------------------------------------------------------------------
void drawShopTopScreen() {
  const uint16_t BG_LIST = 0x000F;
  const int16_t  LIST_Y  = MENU_H;
  const int16_t  WALL_Y  = 99;
  const int16_t  ROW_H   = (WALL_Y - LIST_Y) / 3;
  static const char* TOP_NAMES[3] = { "きがえ", "かぐ", "そのた" };

  spr.fillRect(0, LIST_Y, W, WALL_Y - LIST_Y, BG_LIST);

  for (int i = 0; i < 3; i++) {
    int16_t  iy  = LIST_Y + i * ROW_H;
    bool     sel = (i == shopTopCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG_LIST;
    if (sel) spr.fillRect(0, iy, W - 3, ROW_H, rbg);

    int16_t ty = iy + (ROW_H - 12) / 2;
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(TOP_NAMES[i], 24, ty);
    spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
    spr.drawString("→", W - 28, ty);
  }

  drawShopRoomDecor();
}

// -----------------------------------------------------------------------
// ショップ：サブ階層（きがえ→4種 / かぐ→9種、スクロール対応）
// -----------------------------------------------------------------------
void drawShopSubScreen() {
  const uint16_t BG_LIST = 0x000F;
  const int16_t  LIST_Y  = MENU_H;
  const int16_t  WALL_Y  = 99;
  const int16_t  ROW_H   = (WALL_Y - LIST_Y) / 5;

  int8_t subCount = (shopTopCursor == 0) ? (int8_t)4 : (int8_t)NUM_FURN_CAT;

  spr.fillRect(0, LIST_Y, W, WALL_Y - LIST_Y, BG_LIST);

  for (int row = 0; row < 5; row++) {
    int idx = shopSubScroll + row;
    if (idx >= subCount) break;

    int16_t  iy  = LIST_Y + row * ROW_H;
    bool     sel = (idx == shopSubCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG_LIST;
    if (sel) spr.fillRect(0, iy, W - 3, ROW_H, rbg);

    int16_t ty   = iy + (ROW_H - 12) / 2;
    const char* name = (shopTopCursor == 0) ? SHOP_SEC_KIGAE_NAMES[idx] : FURN_CAT_NAMES[idx];
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(name, 24, ty);
    spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
    spr.drawString("→", W - 28, ty);
  }

  if (subCount > 5) {
    const int16_t SBX = W - 3;
    const int16_t SBH = WALL_Y - LIST_Y;
    spr.fillRect(SBX, LIST_Y, 3, SBH, 0x2945);
    int16_t thumbH = (int16_t)(SBH * 5 / subCount);
    int16_t thumbY = LIST_Y + (int16_t)((int32_t)shopSubScroll * (SBH - thumbH) / (subCount - 5));
    spr.fillRect(SBX, thumbY, 3, thumbH, 0x528A);
  }

  drawShopRoomDecor();
}

// -----------------------------------------------------------------------
// ショップ画面
// -----------------------------------------------------------------------
// レイアウト (全240×135px、メニューバーy=0..14は redraw() が担当):
//   y=14..99  : 商品リスト（5行×17px、スクロール対応、現在セクション内のみ）
//   y=99..125 : 店内壁面
//   y=125..135: 床（薄い水色）
void drawShopScreen() {
  const uint16_t BG_LIST  = 0x000F;

  const int16_t LIST_Y = MENU_H;   // 14
  const int16_t WALL_Y = 99;
  const int16_t ROW_H  = (WALL_Y - LIST_Y) / 5;  // = 17

  spr.fillRect(0, LIST_Y, W, WALL_Y - LIST_Y, BG_LIST);

  for (int row = 0; row < 5; row++) {
    int      relIdx = shopScroll + row;
    if (relIdx >= shopSecCount) break;

    int16_t  iy  = LIST_Y + row * ROW_H;
    bool     sel = (relIdx == shopCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG_LIST;
    if (sel) spr.fillRect(0, iy, W - 3, ROW_H, rbg);

    int16_t mid = iy + ROW_H / 2;
    int16_t ty  = iy + (ROW_H - 12) / 2;

    if (shopTopCursor == 2 && relIdx == 6) {
      // ---- えいようざい（そのた専用、flat idx空間の外で特別扱い）----
      spr.fillRoundRect(10, mid - 5, 10, 10, 2, 0x87FF);
      spr.drawRoundRect(10, mid - 5, 10, 10, 2, TFT_BLACK);
      spr.fillRect(13, mid - 3, 4, 6, TFT_WHITE);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString("えいようざい", 24, ty);
      spr.setFont(&fonts::Font0);
      char stk[10]; snprintf(stk, sizeof(stk), "x%d", (int)eiyouzaiCount);
      spr.setTextColor(sel ? (uint16_t)0xAD75 : (uint16_t)0x528A, rbg);
      spr.drawString(stk, W - 70, mid - 3);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString("¥1000", W - 46, ty);
      continue;
    }

    int idx = shopSecStart + relIdx;  // セクション内の相対idx → 全体の絶対idx
    if (idx < 5) {
      // ---- カラースプレー ----
      spr.fillCircle(14, mid, 4, SPRAY_COLORS[idx]);
      spr.drawCircle(14, mid, 4, TFT_BLACK);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString("カラースプレー", 24, ty);
      spr.setTextColor(SPRAY_COLORS[idx], rbg);
      spr.drawString(SPRAY_NAMES[idx], 24 + (int16_t)spr.textWidth("カラースプレー") + 2, ty);
      if (ownedSpray[idx]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString("¥120", W - 42, ty);
      }

    } else if (idx < 7) {
      // ---- 種 ----
      int si = idx - 5;
      spr.fillCircle(14, mid, 4, SEED_COLORS[si]);
      spr.drawCircle(14, mid, 4, TFT_BLACK);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString("たね：", 24, ty);
      spr.setTextColor(SEED_COLORS[si], rbg);
      spr.drawString(SEED_NAMES[si], 24 + (int16_t)spr.textWidth("たね：") + 1, ty);
      spr.setFont(&fonts::Font0);
      char stk[6]; snprintf(stk, sizeof(stk), "x%d", (int)seedStock[si]);
      spr.setTextColor(sel ? (uint16_t)0xAD75 : (uint16_t)0x528A, rbg);
      spr.drawString(stk, W - 66, mid - 3);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString("¥100", W - 42, ty);

    } else if (idx < 11) {
      // ---- 地図 ----
      int mi      = idx - 7;
      int spotIdx = (int)MAP_SHOP_SPOT[mi];
      // 地図アイコン（小さな四角＋十字線）
      uint16_t iconC = mapUnlocked[spotIdx] ? (uint16_t)0x528A : (sel ? TFT_WHITE : (uint16_t)0x8410);
      spr.drawRect(7, mid - 4, 12, 9, iconC);
      spr.drawFastHLine(8, mid, 10, sel ? (uint16_t)0x07E0 : (uint16_t)0x4208);
      spr.drawFastVLine(13, mid - 3, 7, sel ? (uint16_t)0x07E0 : (uint16_t)0x4208);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(MAP_SHOP_NAMES[mi], 24, ty);
      if (mapUnlocked[spotIdx]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString("¥1500", W - 44, ty);
      }

    } else if (idx < 15) {
      // ---- ぼうし ----
      int hi = idx - 11;
      spr.fillRect(12, mid - 4, 8, 5, 0xA514);
      spr.fillRect( 9, mid,     14, 3, 0xA514);
      spr.drawRect(12, mid - 4, 8, 5, TFT_BLACK);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString("ぼうし：", 28, ty);
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString(HAT_NAMES[hi], 28 + (int16_t)spr.textWidth("ぼうし：") + 1, ty);
      if (ownedHat[hi]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString("¥300", W - 42, ty);
      }

    } else if (idx < 19) {
      // ---- からだ ----
      int bi = idx - 15;
      spr.fillEllipse(12, mid, 4, 3, 0xF81F);
      spr.fillEllipse(20, mid, 4, 3, 0xF81F);
      spr.fillCircle(16, mid, 2, 0xF800);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString("からだ：", 28, ty);
      spr.setTextColor(0xF81F, rbg);
      spr.drawString(BODY_ACC_NAMES[bi], 28 + (int16_t)spr.textWidth("からだ：") + 1, ty);
      if (ownedBody[bi]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString("¥300", W - 42, ty);
      }
    } else if (idx < 23) {
      // ---- おまもり ----
      int oi = idx - 19;
      uint16_t occ = OMAMORI_COLORS[oi];
      spr.fillTriangle(14, mid - 5, 10, mid, 18, mid, occ);
      spr.fillTriangle(10, mid, 18, mid, 14, mid + 5, occ);
      spr.drawLine(14, mid-5, 10, mid, TFT_BLACK);
      spr.drawLine(14, mid-5, 18, mid, TFT_BLACK);
      spr.drawLine(10, mid, 14, mid+5, TFT_BLACK);
      spr.drawLine(18, mid, 14, mid+5, TFT_BLACK);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(OMAMORI_NAMES[oi], 28, ty);
      if (ownedOmamori[oi]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        char pbuf[10]; snprintf(pbuf, sizeof(pbuf), "¥%ld", (long)OMAMORI_PRICES[oi]);
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString(pbuf, W - 54, ty);
      }
    } else {
      // ---- 家具 (idx 23-69) ----
      int fi  = idx - 23;
      int cat = 0;
      while (cat < NUM_FURN_CAT - 1 && fi >= furnOwnOffset[cat + 1]) cat++;
      int var = fi - furnOwnOffset[cat] + 1;
      // ソファアイコン（小）
      spr.fillRect(7, mid - 2, 12, 5, 0x9673);
      spr.fillRect(7, mid - 5,  3, 7, 0x9673);
      spr.fillRect(16, mid - 5, 3, 7, 0x9673);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(FURN_CAT_NAMES[cat], 26, ty);
      spr.setTextColor(sel ? (uint16_t)0xC0FF : (uint16_t)0x7BEF, rbg);
      spr.drawString(FURN_VAR_NAMES[cat][var], 26 + (int16_t)spr.textWidth(FURN_CAT_NAMES[cat]) + 2, ty);
      if (ownedFurn[fi]) {
        spr.setTextColor(0x528A, rbg);
        spr.drawString("もちもの", W - 60, ty);
      } else {
        char pbuf[10]; snprintf(pbuf, sizeof(pbuf), "¥%ld", (long)FURN_SHOP_PRICES[fi]);
        spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
        spr.drawString(pbuf, W - 50, ty);
      }
    }
  }

  // スクロールインジケーター（右端の縦バー）
  if (shopSecCount > 5) {
    const int16_t SBX = W - 3;
    const int16_t SBH = WALL_Y - LIST_Y;
    spr.fillRect(SBX, LIST_Y, 3, SBH, 0x2945);
    int16_t thumbH = (int16_t)(SBH * 5 / shopSecCount);
    int16_t thumbY = LIST_Y + (int16_t)((int32_t)shopScroll * (SBH - thumbH) / (shopSecCount - 5));
    spr.fillRect(SBX, thumbY, 3, thumbH, 0x528A);
  }

  drawShopRoomDecor();
}

// -----------------------------------------------------------------------
// きがえ：カテゴリ選択画面
// -----------------------------------------------------------------------
void drawKigaeScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  const char*   catNames[4] = { "ボディカラー", "ぼうし", "からだ", "おまもり" };
  const int16_t CAT_H = 26, GAP = 3, TOP = MENU_H + 4;

  for (int i = 0; i < 4; i++) {
    int16_t  iy  = TOP + i * (CAT_H + GAP);
    bool     sel = (i == kigaeCategoryCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : (uint16_t)0x1010;
    spr.fillRect(8, iy, W - 16, CAT_H, rbg);
    spr.drawRect(8, iy, W - 16, CAT_H, sel ? (uint16_t)TFT_WHITE : (uint16_t)0x2945);

    int16_t icx = 26, icy = iy + CAT_H / 2;
    if (i == 0) {
      spr.fillCircle(icx, icy, 6, PET_BODY_COLORS[petColorIdx]);
      spr.drawCircle(icx, icy, 6, sel ? (uint16_t)TFT_WHITE : TFT_BLACK);
    } else if (i == 1) {
      spr.fillRect(icx - 4, icy - 4, 8, 5, 0xA514);
      spr.fillRect(icx - 6, icy,     12, 3, 0xA514);
      spr.drawRect(icx - 4, icy - 4, 8, 5, TFT_BLACK);
    } else if (i == 2) {
      spr.fillEllipse(icx - 4, icy, 3, 2, 0xF81F);
      spr.fillEllipse(icx + 4, icy, 3, 2, 0xF81F);
      spr.fillCircle(icx, icy, 2, 0xF800);
    } else {
      uint16_t occ = (equippedOmamori >= 0) ? OMAMORI_COLORS[equippedOmamori] : (uint16_t)0x528A;
      spr.fillTriangle(icx, icy - 5, icx - 4, icy, icx + 4, icy, occ);
      spr.fillTriangle(icx - 4, icy, icx + 4, icy, icx, icy + 5, occ);
      spr.drawLine(icx, icy-5, icx-4, icy, TFT_BLACK);
      spr.drawLine(icx, icy-5, icx+4, icy, TFT_BLACK);
      spr.drawLine(icx-4, icy, icx, icy+5, TFT_BLACK);
      spr.drawLine(icx+4, icy, icx, icy+5, TFT_BLACK);
    }

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(catNames[i], 42, iy + (CAT_H - 12) / 2);
  }
}

// -----------------------------------------------------------------------
// きがえ：ボディカラー選択画面
// -----------------------------------------------------------------------
void drawKigaeColorScreen() {
  const uint16_t BG      = 0x000F;
  const int16_t  ROW_H   = 22;
  const int16_t  VISIBLE = 5;
  const int16_t  LIST_Y  = MENU_H + 4;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  int availIdx[12], availCount = 0;
  availIdx[availCount++] = 0;
  for (int i = 0; i < 11; i++) if (ownedSpray[i]) availIdx[availCount++] = i + 1;

  const char* cnames[] = { "デフォルト", "あか", "あお", "きいろ", "みどり", "むらさき",
                            "みずいろ", "ピンク", "グレー", "ラブリー", "パンダ", "クリスマス" };

  for (int row = 0; row < VISIBLE; row++) {
    int listIdx = kigaeScroll + row;
    if (listIdx >= availCount) break;
    int      ci  = availIdx[listIdx];
    int16_t  iy  = LIST_Y + row * ROW_H;
    bool     sel = (listIdx == kigaeCursor);
    bool     equipped = ((int)petColorIdx == ci);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    uint16_t circColor = (ci == 0) ? (uint16_t)0xFFFF : SPRAY_COLORS[ci - 1];
    spr.fillCircle(18, iy + ROW_H / 2, 7, circColor);
    spr.drawCircle(18, iy + ROW_H / 2, 7, sel ? TFT_WHITE : TFT_BLACK);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(cnames[ci], 32, iy + (ROW_H - 12) / 2);

    if (equipped) {
      spr.setFont(&fonts::Font2);
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString("ON", W - 22, iy + ROW_H / 2 - 5);
    }
  }

  if (availCount > VISIBLE) {
    const int16_t SBX = W - 3;
    const int16_t SBH = VISIBLE * ROW_H;
    spr.fillRect(SBX, LIST_Y, 3, SBH, 0x2945);
    int16_t tH = (int16_t)(SBH * VISIBLE / availCount);
    int16_t tY = LIST_Y + (int16_t)((int32_t)kigaeScroll * (SBH - tH) / (availCount - VISIBLE));
    spr.fillRect(SBX, tY, 3, tH, 0x528A);
  }
}

// -----------------------------------------------------------------------
// きがえ：ぼうし選択画面
// -----------------------------------------------------------------------
void drawKigaeHatScreen() {
  const uint16_t BG      = 0x000F;
  const int16_t  ROW_H   = 22;
  const int8_t   VISIBLE = 5;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  int8_t hatList[NUM_HATS + 1]; int hcnt = 0;
  hatList[hcnt++] = -1;
  for (int i = 0; i < NUM_HATS; i++) if (ownedHat[i]) hatList[hcnt++] = (int8_t)i;

  for (int i = kigaeScroll; i < hcnt && i < kigaeScroll + VISIBLE; i++) {
    int8_t   hi  = hatList[i];
    int16_t  row = i - kigaeScroll;
    int16_t  iy  = MENU_H + 4 + row * ROW_H;
    bool     sel = (i == kigaeCursor);
    bool     equipped = (equippedHat == hi);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    int16_t icx = 18, icy = iy + ROW_H / 2;
    if (hi < 0) {
      spr.drawCircle(icx, icy, 6, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx - 4, icy - 4, icx + 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx + 4, icy - 4, icx - 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
    } else {
      spr.fillRect(icx - 5, icy - 4, 10, 5, 0xA514);
      spr.fillRect(icx - 7, icy,     14, 2, 0xA514);
      spr.drawRect(icx - 5, icy - 4, 10, 5, TFT_BLACK);
    }

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(hi < 0 ? "なし" : HAT_NAMES[hi], 32, iy + (ROW_H - 12) / 2);

    if (equipped) {
      spr.setFont(&fonts::Font2);
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString("ON", W - 22, iy + ROW_H / 2 - 5);
    }
  }
  // スクロールインジケータ
  if (hcnt > VISIBLE) {
    if (kigaeScroll > 0)
      spr.fillTriangle(W - 8, MENU_H + 8, W - 4, MENU_H + 2, W, MENU_H + 8, 0x528A);
    if (kigaeScroll + VISIBLE < hcnt)
      spr.fillTriangle(W - 8, H - 4, W - 4, H, W, H - 4, 0x528A);
  }
}

// -----------------------------------------------------------------------
// きがえ：からだアクセサリー選択画面
// -----------------------------------------------------------------------
void drawKigaeBodyScreen() {
  const uint16_t BG      = 0x000F;
  const int16_t  ROW_H   = 22;
  const int8_t   VISIBLE = 5;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  int8_t bodyList[9]; int bcnt = 0;
  bodyList[bcnt++] = -1;
  for (int i = 0; i < 8; i++) if (ownedBody[i]) bodyList[bcnt++] = (int8_t)i;

  for (int i = kigaeScroll; i < bcnt && i < kigaeScroll + VISIBLE; i++) {
    int8_t   bi  = bodyList[i];
    int16_t  row = i - kigaeScroll;
    int16_t  iy  = MENU_H + 4 + row * ROW_H;
    bool     sel = (i == kigaeCursor);
    bool     equipped = (equippedBody == bi);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    int16_t icx = 18, icy = iy + ROW_H / 2;
    if (bi < 0) {
      spr.drawCircle(icx, icy, 6, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx - 4, icy - 4, icx + 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx + 4, icy - 4, icx - 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
    } else {
      spr.fillEllipse(icx - 4, icy, 3, 2, 0xF81F);
      spr.fillEllipse(icx + 4, icy, 3, 2, 0xF81F);
      spr.fillCircle(icx, icy, 2, 0xF800);
    }

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(bi < 0 ? "なし" : BODY_ACC_NAMES[bi], 32, iy + (ROW_H - 12) / 2);

    if (equipped) {
      spr.setFont(&fonts::Font2);
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString("ON", W - 22, iy + ROW_H / 2 - 5);
    }
  }
  // スクロールインジケータ
  if (bcnt > VISIBLE) {
    if (kigaeScroll > 0)
      spr.fillTriangle(W - 8, MENU_H + 8, W - 4, MENU_H + 2, W, MENU_H + 8, 0x528A);
    if (kigaeScroll + VISIBLE < bcnt)
      spr.fillTriangle(W - 8, H - 4, W - 4, H, W, H - 4, 0x528A);
  }
}

// -----------------------------------------------------------------------
// きがえ：おまもり選択画面
// -----------------------------------------------------------------------
void drawKigaeOmamoriScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  int8_t oList[5]; int ocnt = 0;
  oList[ocnt++] = -1;
  for (int i = 0; i < 4; i++) if (ownedOmamori[i]) oList[ocnt++] = (int8_t)i;

  const int16_t ROW_H = 22;
  for (int i = 0; i < ocnt; i++) {
    int8_t   oi  = oList[i];
    int16_t  iy  = MENU_H + 4 + i * ROW_H;
    bool     sel = (i == kigaeCursor);
    bool     equipped = (equippedOmamori == oi);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    int16_t icx = 18, icy = iy + ROW_H / 2;
    if (oi < 0) {
      spr.drawCircle(icx, icy, 6, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx - 4, icy - 4, icx + 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
      spr.drawLine(icx + 4, icy - 4, icx - 4, icy + 4, sel ? (uint16_t)0x528A : (uint16_t)0x4208);
    } else {
      uint16_t occ = OMAMORI_COLORS[oi];
      spr.fillTriangle(icx, icy - 5, icx - 4, icy, icx + 4, icy, occ);
      spr.fillTriangle(icx - 4, icy, icx + 4, icy, icx, icy + 5, occ);
      spr.drawLine(icx, icy-5, icx-4, icy, TFT_BLACK);
      spr.drawLine(icx, icy-5, icx+4, icy, TFT_BLACK);
      spr.drawLine(icx-4, icy, icx, icy+5, TFT_BLACK);
      spr.drawLine(icx+4, icy, icx, icy+5, TFT_BLACK);
    }

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(oi < 0 ? "なし" : OMAMORI_NAMES[oi], 32, iy + (ROW_H - 12) / 2);

    if (equipped) {
      spr.setFont(&fonts::Font2);
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString("ON", W - 22, iy + ROW_H / 2 - 5);
    }
  }
}

// -----------------------------------------------------------------------
// そうこ：カテゴリ選択画面
// -----------------------------------------------------------------------
void drawStorageScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  const char* cats[2]     = { "たね", "はたけのみのり" };
  const int16_t CAT_Y[2]  = { (int16_t)(MENU_H + 22), (int16_t)(MENU_H + 64) };
  const int16_t CAT_H     = 38;
  const uint16_t ICO_C[2] = { 0x07E0, 0xF800 };

  for (int i = 0; i < 2; i++) {
    bool     sel  = (i == (int)storageCategoryCursor);
    uint16_t rbg  = sel ? (uint16_t)0x2945 : (uint16_t)0x1010;
    spr.fillRect(8, CAT_Y[i], W - 16, CAT_H, rbg);
    spr.drawRect(8, CAT_Y[i], W - 16, CAT_H, sel ? (uint16_t)TFT_WHITE : (uint16_t)0x2945);

    spr.fillCircle(26, CAT_Y[i] + CAT_H / 2, 7, ICO_C[i]);
    spr.drawCircle(26, CAT_Y[i] + CAT_H / 2, 7, sel ? (uint16_t)TFT_WHITE : TFT_BLACK);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(cats[i], 42, CAT_Y[i] + (CAT_H - 12) / 2);

    int total = 0;
    if (i == 0) { for (int j = 0; j < NUM_SEEDS; j++) total += (int)seedStock[j]; }
    else         { for (int j = 0; j < NUM_SEEDS; j++) total += (int)farmFruits[j]; }
    spr.setFont(&fonts::Font2);
    char buf[10]; snprintf(buf, sizeof(buf), "(%d)", total);
    spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
    spr.drawString(buf, W - 56, CAT_Y[i] + (CAT_H - 8) / 2);
  }

}

// -----------------------------------------------------------------------
// そうこ：たね一覧（3×3グリッド）
// -----------------------------------------------------------------------
void drawStorageSeedScreen() {
  const uint16_t BG   = 0x000F;
  const int16_t  COLS = 3, ROWS = 3;
  const int16_t  CW   = W / COLS;
  const int16_t  TOP  = MENU_H + 16;
  const int16_t  CH   = (H - TOP - 2) / ROWS;

  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xCE79, BG);
  spr.drawString("たね", 8, MENU_H + 2);

  for (int i = 0; i < NUM_SEEDS; i++) {
    int16_t  cx     = (i % COLS) * CW;
    int16_t  cy     = TOP + (i / COLS) * CH;
    bool     hasStk = (seedStock[i] > 0);
    uint16_t slotBg = hasStk ? (uint16_t)0x1010 : BG;
    spr.fillRect(cx + 1, cy + 1, CW - 2, CH - 2, slotBg);
    spr.drawRect(cx, cy, CW, CH, 0x2945);

    spr.fillCircle(cx + 9, cy + CH / 2, 6, hasStk ? SEED_COLORS[i] : (uint16_t)0x2945);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(hasStk ? TFT_WHITE : (uint16_t)0x4208, slotBg);
    spr.drawString(SEED_NAMES[i], cx + 18, cy + 3);

    spr.setFont(&fonts::Font2);
    char buf[6]; snprintf(buf, sizeof(buf), "x%d", (int)seedStock[i]);
    spr.setTextColor(hasStk ? (uint16_t)0xFFE0 : (uint16_t)0x528A, slotBg);
    spr.drawString(buf, cx + 18, cy + CH - 12);
  }

}

// -----------------------------------------------------------------------
// そうこ：はたけのみのり一覧（3×3グリッド）
// -----------------------------------------------------------------------
void drawStorageFruitScreen() {
  const uint16_t BG   = 0x000F;
  const int16_t  COLS = 3, ROWS = 3;
  const int16_t  CW   = W / COLS;
  const int16_t  TOP  = MENU_H + 16;
  const int16_t  CH   = (H - TOP - 2) / ROWS;

  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xCE79, BG);
  spr.drawString("はたけのみのり", 8, MENU_H + 2);

  for (int i = 0; i < NUM_SEEDS; i++) {
    int16_t  cx     = (i % COLS) * CW;
    int16_t  cy     = TOP + (i / COLS) * CH;
    bool     hasFrt = (farmFruits[i] > 0);
    uint16_t slotBg = hasFrt ? (uint16_t)0x1010 : BG;
    spr.fillRect(cx + 1, cy + 1, CW - 2, CH - 2, slotBg);
    spr.drawRect(cx, cy, CW, CH, 0x2945);

    spr.fillCircle(cx + 9, cy + CH / 2, 6, hasFrt ? SEED_COLORS[i] : (uint16_t)0x2945);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(hasFrt ? TFT_WHITE : (uint16_t)0x4208, slotBg);
    spr.drawString(FRUIT_NAMES[i], cx + 18, cy + 3);

    spr.setFont(&fonts::Font2);
    char buf[6]; snprintf(buf, sizeof(buf), "x%d", (int)farmFruits[i]);
    spr.setTextColor(hasFrt ? (uint16_t)0xFFE0 : (uint16_t)0x528A, slotBg);
    spr.drawString(buf, cx + 18, cy + CH - 12);
  }

}

// -----------------------------------------------------------------------
// ずかん：たね一覧（3×3グリッド、一度でも入手したかのみ表示・個数なし）
// -----------------------------------------------------------------------
void drawZukanSeedScreen() {
  const uint16_t BG   = 0x000F;
  const int16_t  COLS = 3, ROWS = 3;
  const int16_t  CW   = W / COLS;
  const int16_t  TOP  = MENU_H + 16;
  const int16_t  CH   = (H - TOP - 2) / ROWS;

  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xCE79, BG);
  spr.drawString("たね", 8, MENU_H + 2);

  for (int i = 0; i < NUM_SEEDS; i++) {
    int16_t  cx    = (i % COLS) * CW;
    int16_t  cy    = TOP + (i / COLS) * CH;
    bool     got   = seedEverGot[i];
    uint16_t slotBg = got ? (uint16_t)0x1010 : BG;
    spr.fillRect(cx + 1, cy + 1, CW - 2, CH - 2, slotBg);
    spr.drawRect(cx, cy, CW, CH, 0x2945);

    spr.fillCircle(cx + 9, cy + CH / 2, 6, got ? SEED_COLORS[i] : (uint16_t)0x2945);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(got ? TFT_WHITE : (uint16_t)0x4208, slotBg);
    spr.drawString(got ? SEED_NAMES[i] : "？？？", cx + 18, cy + (CH - 12) / 2);
  }
}

// -----------------------------------------------------------------------
// ずかん：はたけのみのり一覧（3×3グリッド、一度でも入手したかのみ表示・個数なし）
// -----------------------------------------------------------------------
void drawZukanFruitScreen() {
  const uint16_t BG   = 0x000F;
  const int16_t  COLS = 3, ROWS = 3;
  const int16_t  CW   = W / COLS;
  const int16_t  TOP  = MENU_H + 16;
  const int16_t  CH   = (H - TOP - 2) / ROWS;

  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xCE79, BG);
  spr.drawString("はたけのみのり", 8, MENU_H + 2);

  for (int i = 0; i < NUM_SEEDS; i++) {
    int16_t  cx    = (i % COLS) * CW;
    int16_t  cy    = TOP + (i / COLS) * CH;
    bool     got   = fruitEverGot[i];
    uint16_t slotBg = got ? (uint16_t)0x1010 : BG;
    spr.fillRect(cx + 1, cy + 1, CW - 2, CH - 2, slotBg);
    spr.drawRect(cx, cy, CW, CH, 0x2945);

    spr.fillCircle(cx + 9, cy + CH / 2, 6, got ? SEED_COLORS[i] : (uint16_t)0x2945);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(got ? TFT_WHITE : (uint16_t)0x4208, slotBg);
    spr.drawString(got ? FRUIT_NAMES[i] : "？？？", cx + 18, cy + (CH - 12) / 2);
  }
}

// -----------------------------------------------------------------------
// ずかん：トップ画面（5カテゴリ選択）
// -----------------------------------------------------------------------
void drawZukanScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  const char* cats[6] = { "たからもの", "たね", "はたけのみのり", "きがえ", "かぐ", "トロフィー" };
  const int16_t TOP   = MENU_H + 6;
  const int16_t ROW_H = (H - TOP - 2) / 6;

  spr.setFont(&fonts::efontJA_12);
  for (int i = 0; i < 6; i++) {
    int16_t  iy  = TOP + i * ROW_H;
    bool     sel = (i == zukanCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(cats[i], 14, iy + (ROW_H - 12) / 2);

    spr.setFont(&fonts::Font2);
    spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
    spr.drawString("->", W - 22, iy + (ROW_H - 8) / 2);
    spr.setFont(&fonts::efontJA_12);
  }
}

// -----------------------------------------------------------------------
// ずかん：たからもの マップ一覧画面
// -----------------------------------------------------------------------
void drawZukanTreasureScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  // タイトル
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  const char* title = "たからもの";
  spr.drawString(title, (W - (int16_t)spr.textWidth(title)) / 2, MENU_H + 2);

  // マップリスト
  const int16_t LIST_TOP = MENU_H + 16;
  const int16_t ROW_H    = (H - LIST_TOP - 4) / NUM_SANPO_SPOTS;

  for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
    int16_t  iy      = LIST_TOP + i * ROW_H;
    bool     sel     = (i == zukanMapCursor);
    bool     locked  = !mapUnlocked[i];
    uint16_t rbg     = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    spr.setFont(&fonts::efontJA_12);
    if (locked) {
      // ロック中はグレーアウト＋名前を隠す
      spr.setTextColor(sel ? (uint16_t)0x8410 : (uint16_t)0x4208, rbg);
      spr.drawString("???????", 14, iy + (ROW_H - 12) / 2);
      spr.setFont(&fonts::Font0);
      spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString("LOCK", W - 30, iy + (ROW_H - 6) / 2);
    } else {
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(SANPO_SPOTS[i].name, 14, iy + (ROW_H - 12) / 2);
      // 収集数 X/7
      int tc = 0;
      for (int b = 0; b < 7; b++) if ((treasureBits[i] >> b) & 1) tc++;
      spr.setFont(&fonts::Font2);
      char buf[6]; snprintf(buf, sizeof(buf), "%d/7", tc);
      uint16_t cc = (tc >= 7) ? (uint16_t)0xFFE0 : (sel ? (uint16_t)0xC618 : (uint16_t)0x528A);
      spr.setTextColor(cc, rbg);
      spr.drawString(buf, W - 30, iy + (ROW_H - 8) / 2);
    }
  }

}

// -----------------------------------------------------------------------
// ずかん：マップ別たからもの一覧画面
// -----------------------------------------------------------------------
void drawZukanMapScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  // タイトル
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, BG);
  char title[32];
  snprintf(title, sizeof(title), "たからもの：%s", SANPO_SPOTS[zukanMapCursor].name);
  spr.drawString(title, 8, MENU_H + 2);

  // たからものアイコン（7個横並び）
  // r=10, center-to-center=30px, 7個で200px → 左端x=20, 中心=30+i*30
  const int16_t ICON_R  = 10;
  const int16_t ICON_SP = 30;
  const int16_t ICON_CY = MENU_H + 16 + 4 + ICON_R;   // = 44
  const int16_t ICON_X0 = (W - (6 * ICON_SP + 2 * ICON_R)) / 2 + ICON_R;  // = 30

  bool    mapLocked = !mapUnlocked[zukanMapCursor];
  uint8_t bits      = mapLocked ? 0 : treasureBits[zukanMapCursor];

  for (int i = 0; i < 7; i++) {
    int16_t cx  = ICON_X0 + i * ICON_SP;
    bool    sel = (i == zukanTreasureCursor);
    if (sel) spr.drawCircle(cx, ICON_CY, ICON_R + 2, mapLocked ? (uint16_t)0x4208 : (uint16_t)0xFFE0);
    if (mapLocked) {
      // ロック中は全て黒丸＋?
      spr.fillCircle(cx, ICON_CY, ICON_R, 0x2945);
      spr.drawCircle(cx, ICON_CY, ICON_R, 0x4208);
      spr.setFont(&fonts::Font0);
      spr.setTextColor(0x528A, 0x2945);
      spr.drawString("?", cx - 2, ICON_CY - 3);
    } else {
      drawTreasureIcon(cx, ICON_CY, ICON_R, zukanMapCursor, (int8_t)i, (bits >> i) & 1);
    }
  }

  spr.setFont(&fonts::efontJA_12);
  if (mapLocked) {
    // ロック中: アンロック手段を案内
    spr.setTextColor(0x4208, BG);
    const char* lmsg = "????????";
    spr.drawString(lmsg, (W - (int16_t)spr.textWidth(lmsg)) / 2, ICON_CY + ICON_R + 6);
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, BG);
    spr.drawString("chizu wo kattene!", (W - (int16_t)spr.textWidth("chizu wo kattene!")) / 2, ICON_CY + ICON_R + 22);
  } else {
    // 選択中のたからもの名・ヒント
    bool selAcq = (bits >> zukanTreasureCursor) & 1;
    if (selAcq) {
      const char* tname = TREASURE_NAMES[zukanMapCursor][zukanTreasureCursor];
      spr.setTextColor(TREASURE_COLORS[zukanTreasureCursor], BG);
      spr.drawString(tname, (W - (int16_t)spr.textWidth(tname)) / 2, ICON_CY + ICON_R + 6);
      spr.setFont(&fonts::Font2);
      spr.setTextColor(0x528A, BG);
      spr.drawString("A: detail", (W - (int16_t)spr.textWidth("A: detail")) / 2, ICON_CY + ICON_R + 22);
    } else {
      spr.setTextColor(0x528A, BG);
      const char* unk = "？？？";
      spr.drawString(unk, (W - (int16_t)spr.textWidth(unk)) / 2, ICON_CY + ICON_R + 6);
    }
  }

}

// -----------------------------------------------------------------------
// ずかん：たからもの詳細画面
// -----------------------------------------------------------------------
void drawZukanDetailScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  int8_t tidx = zukanTreasureCursor;

  // たからもの名（TREASURE_NAMES から取得）
  const char* tname = TREASURE_NAMES[zukanMapCursor][tidx];
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TREASURE_COLORS[tidx], BG);
  int16_t tnw = (int16_t)spr.textWidth(tname);
  spr.drawString(tname, (W - tnw) / 2, MENU_H + 3);

  // 大きなアイコン（中央・49種固有）
  const int16_t BIG_R = 22;
  const int16_t ICX   = W / 2;
  const int16_t ICY   = MENU_H + 3 + 12 + 6 + BIG_R;  // 57
  drawTreasureIcon(ICX, ICY, BIG_R, zukanMapCursor, tidx, true);

  // 説明文（TREASURE_DESCS から取得）
  const char* desc = TREASURE_DESCS[zukanMapCursor][tidx];
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xC618, BG);
  spr.drawString(desc, (W - (int16_t)spr.textWidth(desc)) / 2, ICY + BIG_R + 8);

}

// -----------------------------------------------------------------------
// ずかん：きがえ サブカテゴリ選択（4件）
// -----------------------------------------------------------------------
void drawZukanKigaeScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  const char* title = "きがえ";
  spr.drawString(title, (W - (int16_t)spr.textWidth(title)) / 2, MENU_H + 2);

  const int16_t TOP   = MENU_H + 16;
  const int16_t ROW_H = (H - TOP - 2) / 4;

  for (int i = 0; i < 4; i++) {
    int16_t  iy  = TOP + i * ROW_H;
    bool     sel = (i == zukanKigaeCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, W - 8, ROW_H, rbg);

    int owned = 0;
    if      (i == 0) { for (int j = 0; j < 11; j++)        if (ownedSpray[j]) owned++; }
    else if (i == 1) { for (int j = 0; j < NUM_HATS; j++)  if (ownedHat[j])   owned++; }
    else if (i == 2) { for (int j = 0; j < 8;  j++)        if (ownedBody[j])  owned++; }
    else             { for (int j = 0; j < 4;  j++) if (ownedOmamori[j]) owned++; }

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(SHOP_SEC_KIGAE_NAMES[i], 14, iy + (ROW_H - 12) / 2);

    spr.setFont(&fonts::Font2);
    char buf[10]; snprintf(buf, sizeof(buf), "%d/%d", owned, (int)ZUKAN_KIGAE_COUNTS[i]);
    uint16_t cc = (owned >= ZUKAN_KIGAE_COUNTS[i]) ? (uint16_t)0xFFE0 : (sel ? (uint16_t)0xC618 : (uint16_t)0x528A);
    spr.setTextColor(cc, rbg);
    spr.drawString(buf, W - 42, iy + (ROW_H - 8) / 2);
  }
}

// -----------------------------------------------------------------------
// ずかん：きがえ アイテム一覧（選択カテゴリ内、スクロール対応）
// -----------------------------------------------------------------------
void drawZukanKigaeListScreen() {
  const uint16_t BG     = 0x000F;
  const int16_t  TOP    = MENU_H;
  const int16_t  LIST_W = (int16_t)(W * 6 / 10);   // 左60%：リスト
  const int16_t  ROW_H  = (H - TOP) / 5;
  int8_t cat   = zukanKigaeCursor;
  int8_t count = ZUKAN_KIGAE_COUNTS[cat];

  spr.fillRect(0, MENU_H, LIST_W, H - MENU_H, BG);

  for (int row = 0; row < 5; row++) {
    int idx = zukanKigaeListScroll + row;
    if (idx >= count) break;

    bool     owned = (cat == 0) ? ownedSpray[idx]   :
                      (cat == 1) ? ownedHat[idx]     :
                      (cat == 2) ? ownedBody[idx]    : ownedOmamori[idx];
    const char* name = (cat == 0) ? SPRAY_NAMES[idx] :
                        (cat == 1) ? HAT_NAMES[idx]   :
                        (cat == 2) ? BODY_ACC_NAMES[idx] : OMAMORI_NAMES[idx];
    uint16_t swatch = (cat == 0) ? SPRAY_COLORS[idx] :
                       (cat == 3) ? OMAMORI_COLORS[idx] : (uint16_t)0x8410;

    int16_t  iy  = TOP + row * ROW_H;
    bool     sel = (idx == zukanKigaeListCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(0, iy, LIST_W - 3, ROW_H, rbg);

    spr.fillCircle(16, iy + ROW_H / 2, 6, owned ? swatch : (uint16_t)0x2945);
    spr.drawCircle(16, iy + ROW_H / 2, 6, sel ? (uint16_t)TFT_WHITE : (uint16_t)0x4208);

    int16_t ty = iy + (ROW_H - 12) / 2;
    spr.setFont(&fonts::efontJA_12);
    if (owned) {
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(name, 28, ty);
    } else {
      spr.setTextColor(sel ? (uint16_t)0x8410 : (uint16_t)0x4208, rbg);
      spr.drawString("？？？", 28, ty);
    }
  }

  if (count > 5) {
    const int16_t SBX = LIST_W - 3;
    const int16_t SBH = H - TOP;
    spr.fillRect(SBX, TOP, 3, SBH, 0x2945);
    int16_t thumbH = (int16_t)(SBH * 5 / count);
    int16_t thumbY = TOP + (int16_t)((int32_t)zukanKigaeListScroll * (SBH - thumbH) / (count - 5));
    spr.fillRect(SBX, thumbY, 3, thumbH, 0x528A);
  }

  // ---- 右40%：プレビュー（デフォルトの真っ白なサティに、選択中のアイテムを適用） ----
  int8_t selIdx = zukanKigaeListCursor;
  bool   selOwned = (cat == 0) ? ownedSpray[selIdx]   :
                     (cat == 1) ? ownedHat[selIdx]     :
                     (cat == 2) ? ownedBody[selIdx]    : ownedOmamori[selIdx];

  spr.fillRect(LIST_W, MENU_H, W - LIST_W, H - MENU_H, 0x18C3);
  spr.drawFastVLine(LIST_W, MENU_H, H - MENU_H, 0x4208);

  int16_t pcx = LIST_W + (W - LIST_W) / 2;
  int16_t pcy = MENU_H + (H - MENU_H) / 2 + 6;

  if (selOwned) {
    uint8_t  saveColorIdx = petColorIdx;
    int8_t   saveHat      = equippedHat;
    int8_t   saveBody     = equippedBody;
    int8_t   saveOmamori  = equippedOmamori;
    bool     saveDizzy    = petDizzy;

    petColorIdx     = 0;
    equippedHat      = -1;
    equippedBody     = -1;
    equippedOmamori  = -1;
    petDizzy         = false;
    if      (cat == 0) petColorIdx    = (uint8_t)(selIdx + 1);
    else if (cat == 1) equippedHat     = selIdx;
    else if (cat == 2) equippedBody    = selIdx;
    else                equippedOmamori = selIdx;

    drawPet(spr, pcx, pcy, 0, false, false);

    petColorIdx    = saveColorIdx;
    equippedHat     = saveHat;
    equippedBody    = saveBody;
    equippedOmamori = saveOmamori;
    petDizzy        = saveDizzy;
  } else {
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, 0x18C3);
    const char* q = "?";
    spr.drawString(q, pcx - 3, pcy - 4);
    spr.drawCircle(pcx, pcy - 1, 16, 0x4208);
  }
}

// -----------------------------------------------------------------------
// ずかん：かぐ サブカテゴリ選択（9件、スクロール対応）
// -----------------------------------------------------------------------
void drawZukanFurnScreen() {
  const uint16_t BG    = 0x000F;
  const int16_t  TOP   = MENU_H;
  const int16_t  ROW_H = (H - TOP) / 5;

  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  for (int row = 0; row < 5; row++) {
    int idx = zukanFurnScroll + row;
    if (idx >= NUM_FURN_CAT) break;

    int16_t  iy  = TOP + row * ROW_H;
    bool     sel = (idx == zukanFurnCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(0, iy, W - 3, ROW_H, rbg);

    int owned = 1;  // v=0（デフォルト）は常に所持扱い
    int total = (int)FURN_NUM_VARS[idx];
    for (int v = 1; v < (int)FURN_NUM_VARS[idx]; v++) if (ownedFurn[furnOwnedIdx(idx, v)]) owned++;

    int16_t ty = iy + (ROW_H - 12) / 2;
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    spr.drawString(FURN_CAT_NAMES[idx], 14, ty);

    spr.setFont(&fonts::Font2);
    char buf[10]; snprintf(buf, sizeof(buf), "%d/%d", owned, total);
    uint16_t cc = (owned >= total) ? (uint16_t)0xFFE0 : (sel ? (uint16_t)0xC618 : (uint16_t)0x528A);
    spr.setTextColor(cc, rbg);
    spr.drawString(buf, W - 42, iy + (ROW_H - 8) / 2);
  }

  if (NUM_FURN_CAT > 5) {
    const int16_t SBX = W - 3;
    const int16_t SBH = H - TOP;
    spr.fillRect(SBX, TOP, 3, SBH, 0x2945);
    int16_t thumbH = (int16_t)(SBH * 5 / NUM_FURN_CAT);
    int16_t thumbY = TOP + (int16_t)((int32_t)zukanFurnScroll * (SBH - thumbH) / (NUM_FURN_CAT - 5));
    spr.fillRect(SBX, thumbY, 3, thumbH, 0x528A);
  }
}

// -----------------------------------------------------------------------
// ずかん：かぐ バリアント一覧（選択カテゴリ内、最大4件）
// -----------------------------------------------------------------------
void drawZukanFurnListScreen() {
  const uint16_t BG     = 0x000F;
  const int16_t  TOP    = MENU_H + 16;
  const int16_t  LIST_W = (int16_t)(W * 6 / 10);   // 左60%：リスト
  int8_t cat   = zukanFurnCursor;
  int8_t count = (int8_t)FURN_NUM_VARS[cat];
  const int16_t ROW_H = (H - TOP - 2) / count;

  spr.fillRect(0, MENU_H, LIST_W, H - MENU_H, BG);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  spr.drawString(FURN_CAT_NAMES[cat], (LIST_W - (int16_t)spr.textWidth(FURN_CAT_NAMES[cat])) / 2, MENU_H + 2);

  for (int v = 0; v < count; v++) {
    bool owned = (v == 0) || ownedFurn[furnOwnedIdx(cat, v)];

    int16_t  iy  = TOP + v * ROW_H;
    bool     sel = (v == zukanFurnListCursor);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(4, iy, LIST_W - 8, ROW_H, rbg);

    int16_t ty = iy + (ROW_H - 12) / 2;
    if (owned) {
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
      spr.drawString(FURN_VAR_NAMES[cat][v], 14, ty);
    } else {
      spr.setTextColor(sel ? (uint16_t)0x8410 : (uint16_t)0x4208, rbg);
      spr.drawString("？？？", 14, ty);
    }
  }

  // ---- 右40%：プレビュー（選択中のバリアントを置いた場合の見た目） ----
  spr.fillRect(LIST_W, MENU_H, W - LIST_W, H - MENU_H, 0x18C3);
  spr.drawFastVLine(LIST_W, MENU_H, H - MENU_H, 0x4208);

  bool selOwned = (zukanFurnListCursor == 0) || ownedFurn[furnOwnedIdx(cat, zukanFurnListCursor)];
  if (selOwned) {
    drawZukanFurnPreview(LIST_W + 4, MENU_H + 4, W - LIST_W - 8, H - MENU_H - 8, cat, zukanFurnListCursor);
  } else {
    int16_t pcx = LIST_W + (W - LIST_W) / 2;
    int16_t pcy = MENU_H + (H - MENU_H) / 2;
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, 0x18C3);
    spr.drawString("?", pcx - 3, pcy - 4);
    spr.drawCircle(pcx, pcy - 1, 16, 0x4208);
  }
}

// -----------------------------------------------------------------------
// ずかん：トロフィー一覧（4ゲーム×3グレード×2モード＝24個を一括表示）
// -----------------------------------------------------------------------
void drawZukanTrophyScreen() {
  const uint16_t BG_NORMAL = 0x000F;
  const uint16_t BG_FEVER  = 0xFD18;
  const int16_t  SEC_H  = (int16_t)((H - MENU_H) / 2);
  const int16_t  ICX[3] = { 168, 190, 212 };

  for (int sec = 0; sec < 2; sec++) {
    bool     fever = (sec == 1);
    int16_t  secY  = (int16_t)(MENU_H + sec * SEC_H);
    uint16_t bg    = fever ? BG_FEVER : BG_NORMAL;
    spr.fillRect(0, secY, W, SEC_H, bg);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(fever ? TFT_BLACK : (uint16_t)0xFFE0, bg);
    spr.drawString(fever ? "フィーバー" : "通常", 4, secY + 1);
    spr.setTextColor(fever ? (uint16_t)0x4208 : (uint16_t)0x528A, bg);
    spr.drawString("銅", ICX[0], secY + 1);
    spr.drawString("銀", ICX[1], secY + 1);
    spr.drawString("金", ICX[2], secY + 1);

    int16_t rowTop = (int16_t)(secY + 13);
    int16_t rowH   = (int16_t)((SEC_H - 13) / NUM_GAMES);
    for (int i = 0; i < NUM_GAMES; i++) {
      int16_t iy = (int16_t)(rowTop + i * rowH);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(fever ? (uint16_t)TFT_BLACK : (uint16_t)0xC618, bg);
      spr.drawString(GAME_NAMES[i], 4, iy);

      bool tb = fever ? trophyBronzeFever[i] : trophyBronze[i];
      bool ts = fever ? trophySilverFever[i] : trophySilver[i];
      bool tg = fever ? trophyGoldFever[i]   : trophyGold[i];
      drawTrophy(ICX[0], iy, 0xC440, tb);
      drawTrophy(ICX[1], iy, 0xC618, ts);
      drawTrophy(ICX[2], iy, 0xFFE0, tg);
    }
  }
  spr.drawFastHLine(0, (int16_t)(MENU_H + SEC_H), W, 0x4208);
}

// -----------------------------------------------------------------------
// さんぽマップ画面
// -----------------------------------------------------------------------
void drawSanpoMapScreen() {
  const uint16_t C_OCEAN = 0x0451;
  const uint16_t C_LAND  = 0x4CA0;
  const int16_t  MAP_X   = 18;
  const int16_t  MAP_Y   = MENU_H;

  // ---- 左端パワーバー（縦・余白なし） ----
  spr.fillRect(0, MENU_H, MAP_X, H - MENU_H, TFT_BLACK);  // 下地を黒で塗りつぶしてドア隠し
  const int16_t BAR_X = 0;
  const int16_t BAR_Y = MENU_H;
  const int16_t BAR_W = 16;
  const int16_t BAR_H = H - MENU_H;
  bool    canGo = (sanpoPower >= SANPO_COST);
  int16_t fillH = (int16_t)((int32_t)sanpoPower * BAR_H / SANPO_POWER_MAX);

  spr.fillRect(BAR_X, BAR_Y, BAR_W, BAR_H, 0x2945);
  if (fillH > 0)
    spr.fillRect(BAR_X, BAR_Y + BAR_H - fillH, BAR_W, fillH,
                 canGo ? (uint16_t)0x07E0 : (uint16_t)0xFC80);
  spr.drawRect(BAR_X, BAR_Y, BAR_W, BAR_H, TFT_BLACK);
  // コストマーカー（黄色横線）
  int16_t costH = (int16_t)((int32_t)SANPO_COST * BAR_H / SANPO_POWER_MAX);
  spr.drawFastHLine(BAR_X, BAR_Y + BAR_H - costH, BAR_W, 0xFFE0);
  // 数値を3桁縦積み（Font0: 6×8px）
  spr.setFont(&fonts::Font0);
  uint16_t numCol = canGo ? (uint16_t)TFT_WHITE : (uint16_t)0xFC80;
  spr.setTextColor(numCol, 0x2945);
  int sp = sanpoPower;
  char ch[2] = {0, 0};
  ch[0] = (sp >= 100) ? ('0' + sp / 100) : ' ';    spr.drawString(ch, BAR_X + 4, BAR_Y + 4);
  ch[0] = (sp >= 10)  ? ('0' + (sp/10)%10) : ' ';  spr.drawString(ch, BAR_X + 4, BAR_Y + 13);
  ch[0] = '0' + sp % 10;                            spr.drawString(ch, BAR_X + 4, BAR_Y + 22);

  // ---- 世界地図（海） ----
  spr.fillRect(MAP_X, MAP_Y, W - MAP_X, H - MAP_Y, C_OCEAN);

  // 大陸（スクリーン絶対座標）
  spr.fillRoundRect( 22, 17, 52, 46, 4, C_LAND);   // 北アメリカ
  spr.fillRoundRect( 40, 66, 30, 52, 5, C_LAND);   // 南アメリカ
  spr.fillRoundRect( 68, 14, 20, 22, 3, C_LAND);   // グリーンランド
  spr.fillRoundRect(100, 16, 28, 36, 3, C_LAND);   // ヨーロッパ
  spr.fillRoundRect( 98, 50, 44, 70, 6, C_LAND);   // アフリカ
  spr.fillRoundRect(125, 14, 82, 68, 4, C_LAND);   // アジア
  spr.fillRoundRect(170, 82, 42, 38, 5, C_LAND);   // オーストラリア

  // マップ枠
  spr.drawRect(MAP_X, MAP_Y, W - MAP_X, H - MAP_Y, 0x2945);

  // ---- スポットマーカー ----
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
    int16_t  sx     = SANPO_SPOTS[i].mapX;
    int16_t  sy     = SANPO_SPOTS[i].mapY;
    bool     sel    = (i == sanpoSpotIdx) && !sanpoSecretSelected;
    bool     locked = !mapUnlocked[i];
    if (sel) {
      uint16_t mc = locked
        ? ((animF & 1) ? (uint16_t)0x8410 : (uint16_t)0x528A)
        : ((animF & 1) ? (uint16_t)0xFFE0 : (uint16_t)0xFB20);
      spr.fillCircle(sx, sy, 5, mc);
      spr.drawCircle(sx, sy, 5, TFT_BLACK);
      spr.drawFastVLine(sx, sy - 11, 7, locked ? (uint16_t)0x8410 : (uint16_t)0xFFE0);
      spr.fillCircle(sx, sy - 12, 2, locked ? (uint16_t)0x8410 : (uint16_t)0xFFE0);
    } else {
      uint16_t pinC = locked ? (uint16_t)0x4208 : (uint16_t)TFT_WHITE;
      spr.fillCircle(sx, sy, 3, pinC);
      spr.drawCircle(sx, sy, 3, 0x8410);
    }
    // ロックアイコン（南京錠の略式: 小さな矩形）
    if (locked) {
      spr.fillRect(sx - 2, sy - 2, 5, 4, 0x4208);
    }
    // コンプリート旗（7個全収集、ロック中は表示しない）
    if (!locked && treasureBits[i] == 0x7F) {
      spr.drawFastVLine(sx + 6, sy - 16, 13, TFT_WHITE);
      spr.fillTriangle(sx + 6, sy - 16, sx + 13, sy - 12, sx + 6, sy - 8, 0xFFE0);
    }
  }

  // ---- ひみつスポット（ずかんコンプリートで右下に出現、？？？）----
  const int16_t SECRET_X = 210, SECRET_Y = 68;
  bool secretUnlocked = isZukanComplete();
  if (secretUnlocked) {
    spr.setFont(&fonts::Font2);
    spr.setTextColor(TFT_WHITE, C_OCEAN);
    spr.drawString("?", (int16_t)(SECRET_X - 3), (int16_t)(SECRET_Y - 18));

    if (sanpoSecretSelected) {
      uint16_t mc = (animF & 1) ? (uint16_t)0xFFE0 : (uint16_t)0xFB20;
      spr.fillCircle(SECRET_X, SECRET_Y, 5, mc);
      spr.drawCircle(SECRET_X, SECRET_Y, 5, TFT_BLACK);
      spr.drawFastVLine(SECRET_X, SECRET_Y - 11, 7, 0xFFE0);
      spr.fillCircle(SECRET_X, SECRET_Y - 12, 2, 0xFFE0);
    } else {
      spr.fillCircle(SECRET_X, SECRET_Y, 3, TFT_WHITE);
      spr.drawCircle(SECRET_X, SECRET_Y, 3, 0x8410);
    }
  }

  if (sanpoSecretSelected) {
    // ---- ひみつスポット名（？？？）----
    const char* label = "？？？";
    spr.setFont(&fonts::efontJA_12);
    int16_t nameW = (int16_t)spr.textWidth(label);
    int16_t nx    = constrain((int16_t)(SECRET_X - nameW / 2), MAP_X + 2, (int16_t)(W - nameW - 2));
    int16_t ny    = constrain((int16_t)(SECRET_Y + 8),         MAP_Y + 2, (int16_t)(H - 26));
    spr.fillRect(nx - 2, ny - 1, nameW + 4, 14, 0x2945);
    spr.drawRect(nx - 2, ny - 1, nameW + 4, 14, 0x528A);
    spr.setTextColor(TFT_WHITE, 0x2945);
    spr.drawString(label, nx, ny);
    return;
  }

  // ---- 選択スポット名（マーカー下に小枠） ----
  int16_t sx   = SANPO_SPOTS[sanpoSpotIdx].mapX;
  int16_t sy   = SANPO_SPOTS[sanpoSpotIdx].mapY;
  spr.setFont(&fonts::efontJA_12);
  int16_t nameW = (int16_t)spr.textWidth(SANPO_SPOTS[sanpoSpotIdx].name);
  int16_t nx    = constrain((int16_t)(sx - nameW / 2), MAP_X + 2, (int16_t)(W - nameW - 2));
  int16_t ny    = constrain((int16_t)(sy + 8),         MAP_Y + 2, (int16_t)(H - 26));
  bool selLocked = !mapUnlocked[sanpoSpotIdx];
  spr.fillRect(nx - 2, ny - 1, nameW + 4, 14, selLocked ? (uint16_t)0x2104 : (uint16_t)0x2945);
  spr.drawRect(nx - 2, ny - 1, nameW + 4, 14, selLocked ? (uint16_t)0x4208 : (uint16_t)0x528A);
  spr.setTextColor(selLocked ? (uint16_t)0x8410 : TFT_WHITE, selLocked ? (uint16_t)0x2104 : (uint16_t)0x2945);
  spr.drawString(SANPO_SPOTS[sanpoSpotIdx].name, nx, ny);

  // ---- 下部ヒント ----
  spr.setFont(&fonts::efontJA_12);
  if (selLocked) {
    spr.setTextColor(0x4208, C_OCEAN);
    spr.drawString("ちずがひつよう！", MAP_X + 4, H - 15);
  } else if (!canGo) {
    spr.setTextColor(0xFC80, C_OCEAN);
    spr.drawString("パワーがたりない", MAP_X + 4, H - 15);
  }

  // ---- 選択スポットのたからもの進捗（右端 7マス、ロック中は非表示） ----
  if (!selLocked) {
    uint8_t tbits = treasureBits[sanpoSpotIdx];
    for (int g = 0; g < 7; g++) {
      uint16_t gc = ((tbits >> g) & 1) ? (uint16_t)0xFFE0 : (uint16_t)0x2945;
      spr.fillRect(W - 40 + g * 5, H - 12, 4, 5, gc);
    }
  }
}

// -----------------------------------------------------------------------
// さんぽ待機画面（パワーゲージ＋ステータス）
// -----------------------------------------------------------------------
void drawSanpoIdleScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, MENU_H, W, H - MENU_H, BG);

  // ラベル
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xC618, BG);
  spr.drawString("おさんぽパワー", 8, MENU_H + 6);

  // ゲージバー
  const int16_t GAU_X = 8;
  const int16_t GAU_Y = MENU_H + 22;
  const int16_t GAU_W = W - 16;   // 224px
  const int16_t GAU_H = 16;
  bool canGo = (sanpoPower >= SANPO_COST);
  int16_t fillW = (int16_t)((int32_t)sanpoPower * GAU_W / SANPO_POWER_MAX);

  spr.fillRect(GAU_X, GAU_Y, GAU_W, GAU_H, 0x2945);
  if (fillW > 0)
    spr.fillRect(GAU_X, GAU_Y, fillW, GAU_H, canGo ? (uint16_t)0x07E0 : (uint16_t)0xFC80);
  spr.drawRect(GAU_X, GAU_Y, GAU_W, GAU_H, TFT_BLACK);

  // 出発コスト位置のマーカー（黄色縦線）
  int16_t costX = GAU_X + (int16_t)((int32_t)SANPO_COST * GAU_W / SANPO_POWER_MAX);
  spr.drawFastVLine(costX, GAU_Y, GAU_H, 0xFFE0);

  // 数値（ゲージ下、中央）
  spr.setFont(&fonts::Font2);
  char numBuf[14];
  snprintf(numBuf, sizeof(numBuf), "%d / %d", sanpoPower, SANPO_POWER_MAX);
  int16_t nw = (int16_t)spr.textWidth(numBuf);
  spr.setTextColor(TFT_WHITE, BG);
  spr.drawString(numBuf, (W - nw) / 2, GAU_Y + GAU_H + 5);

  // ステータスメッセージ
  spr.setFont(&fonts::efontJA_12);
  if (canGo) {
    spr.setTextColor(0x07E0, BG);
    const char* msg = "さんぽにいく！";
    spr.drawString(msg, (W - (int16_t)spr.textWidth(msg)) / 2, MENU_H + 72);
    spr.setTextColor(0xC618, BG);
    const char* btn = "BtnA: しゅっぱつ！";
    spr.drawString(btn, (W - (int16_t)spr.textWidth(btn)) / 2, MENU_H + 88);
  } else {
    spr.setTextColor(0x528A, BG);
    const char* msg = "パワーがたりない...";
    spr.drawString(msg, (W - (int16_t)spr.textWidth(msg)) / 2, MENU_H + 72);
    char req[24];
    snprintf(req, sizeof(req), "あと %d たまるとOK", SANPO_COST - sanpoPower);
    spr.setTextColor(0x4208, BG);
    spr.drawString(req, (W - (int16_t)spr.textWidth(req)) / 2, MENU_H + 88);
  }

  // 操作説明
  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x4208, BG);
  spr.drawString("hold B: back", 8, H - 12);
}

// -----------------------------------------------------------------------
// さんぽ背景（横スクロール背景・装飾のみ。ペット・バーは含まない）
// -----------------------------------------------------------------------
void drawSanpoBg(uint32_t now) {
  // 時刻区分（よるのまちは強制夜）
  bool isDay     = (currentHour >= 6  && currentHour < 17);
  bool isEvening = (currentHour >= 17 && currentHour < 19);
  bool isNight   = (!isDay && !isEvening);

  const uint16_t C_SKY   = isDay     ? (uint16_t)0x867D
                          : isEvening ? (uint16_t)0xFCA0
                          :             (uint16_t)0x0010;
  const uint16_t C_GRASS = SANPO_SPOTS[sanpoSpotIdx].groundColor;
  const uint16_t C_ROAD  = SANPO_SPOTS[sanpoSpotIdx].roadColor;
  const uint16_t C_TREE  = isNight   ? (uint16_t)0x0200 : (uint16_t)0x0400;
  const uint16_t C_TRUNK = isNight   ? (uint16_t)0x2104 : (uint16_t)0xC508;
  const int16_t  ROAD_T  = 70;
  const int16_t  ROAD_B  = 102;
  const int16_t  ROAD_MID = (ROAD_T + ROAD_B) / 2;

  // 背景
  spr.fillRect(0, 0, W, ROAD_T, C_SKY);
  spr.fillRect(0, ROAD_T, W, ROAD_B - ROAD_T, C_ROAD);
  spr.fillRect(0, ROAD_B, W, H - ROAD_B, C_GRASS);
  spr.drawFastHLine(0, ROAD_T, W, TFT_BLACK);
  spr.drawFastHLine(0, ROAD_B, W, TFT_BLACK);

  // センターライン（まち・よるのまち のみ）
  if (sanpoSpotIdx == 3) {
    int16_t dOff = (int16_t)((now / 15) % 48);
    for (int16_t dx = W - dOff; dx > -32; dx -= 48) {
      int16_t x1 = max((int16_t)0, dx);
      int16_t x2 = min((int16_t)W, (int16_t)(dx + 28));
      if (x1 < x2) spr.fillRect(x1, ROAD_MID - 1, x2 - x1, 3, TFT_WHITE);
    }
  }

  // 天体
  if (isNight) {
    // 星
    spr.drawPixel( 30, 12, TFT_WHITE);
    spr.drawPixel( 75,  8, 0xC618);
    spr.drawPixel(140, 18, TFT_WHITE);
    spr.drawPixel(175,  6, 0xC618);
    // 三日月
    spr.fillCircle(208, 17, 9, 0xFFE0);
    spr.fillCircle(211, 14, 7, C_SKY);   // くり抜き
  } else {
    // 太陽（夕方はオレンジ寄り）
    uint16_t sunC = isEvening ? (uint16_t)0xFB20 : (uint16_t)0xFFE0;
    spr.fillCircle(208, 17, 9, sunC);
    spr.drawCircle(208, 17, 9, TFT_BLACK);
  }

  // スポット固有の背景装飾
  if (sanpoSpotIdx == 0) {
    // もり: 奥の丘シルエット（木より遅いスクロールで視差）
    uint16_t C_HILL = isNight ? (uint16_t)0x0100 : (uint16_t)0x0260;
    int16_t  hOff   = (int16_t)((now / 200) % 320);
    for (int h = 0; h < 4; h++) {
      int16_t hx = (int16_t)((uint16_t)(h * 80 + 320 - hOff) % 320) - 40;
      spr.fillTriangle(hx, ROAD_T, hx + 80, ROAD_T, hx + 40, ROAD_T - 28, C_HILL);
    }
    // もり: 木を密に（12本・20px間隔）
    int16_t tOff = (int16_t)((now / 60) % 240);
    for (int t = 0; t < 12; t++) {
      int16_t tx = (int16_t)((uint16_t)(t * 20 + 240 - tOff) % 240) - 8;
      spr.fillRect(tx + 5, ROAD_T - 28, 4, 28, C_TRUNK);
      spr.fillTriangle(tx, ROAD_T - 28, tx + 14, ROAD_T - 28, tx + 7, ROAD_T - 50, C_TREE);
      spr.drawTriangle(tx, ROAD_T - 28, tx + 14, ROAD_T - 28, tx + 7, ROAD_T - 50, TFT_BLACK);
    }
  } else if (sanpoSpotIdx == 1) {
    // うみべ: 白波（3レーン・間引いた密度）
    for (int lane = 0; lane < 3; lane++) {
      int16_t wy   = (int16_t)(ROAD_T + 7 + lane * 8);
      int16_t wOff = (int16_t)((now / (55 + (2 - lane) * 18)) % 48);
      for (int16_t wx = -(int16_t)wOff; wx < W; wx += 48) {
        int16_t x1 = max((int16_t)0, wx);
        int16_t x2 = min((int16_t)W, (int16_t)(wx + 12));
        if (x1 < x2) {
          spr.drawFastHLine(x1, wy,     x2 - x1, TFT_WHITE);
          spr.drawFastHLine(x1, wy + 1, x2 - x1, 0xBDF7);
        }
      }
    }
  } else if (sanpoSpotIdx == 2) {
    // へいげん: 地平線に非常に低い丘のシルエット
    uint16_t C_HILL = isNight ? (uint16_t)0x0200 : (uint16_t)0x0560;
    int16_t  hOff   = (int16_t)((now / 500) % 320);
    for (int h = 0; h < 4; h++) {
      int16_t hx = (int16_t)((uint16_t)(h * 80 + 320 - hOff) % 320) - 40;
      spr.fillTriangle(hx, ROAD_T, hx + 80, ROAD_T, hx + 40, ROAD_T - 14, C_HILL);
    }
  } else if (sanpoSpotIdx == 3) {
    // まち: ビル群シルエット（LCGで固定配置・スクロール）
    uint16_t C_BLDG = isNight ? (uint16_t)0x2945 : (uint16_t)0x39C7;
    uint16_t C_WIN  = isNight ? (uint16_t)0xFFE0 : (uint16_t)0x867D;
    int16_t  bOff   = (int16_t)((now / 150) % 320);
    uint32_t bs = 0xBABE1234u;
    for (int i = 0; i < 12; i++) {
      bs = bs * 1664525u + 1013904223u;
      int16_t bBase = (int16_t)((bs >> 16) % 320);
      bs = bs * 1664525u + 1013904223u;
      int16_t bh = (int16_t)(20 + (bs >> 16) % 42);
      bs = bs * 1664525u + 1013904223u;
      int16_t bw = (int16_t)(14 + (bs >> 16) % 16);
      for (int tile = -1; tile <= 1; tile++) {
        int16_t bx = (int16_t)(bBase + tile * 320 - bOff);
        if (bx + bw > 0 && bx < W) {
          spr.fillRect(bx, ROAD_T - bh, bw, bh, C_BLDG);
          for (int wy = ROAD_T - bh + 4; wy < ROAD_T - 3; wy += 7)
            for (int wx = bx + 3; wx < bx + bw - 3; wx += 5)
              if (wx >= 0 && wx < W) spr.drawPixel(wx, wy, C_WIN);
        }
      }
    }
  } else if (sanpoSpotIdx == 4) {
    // やま: 山々シルエット（遠景+近景・視差スクロール）
    uint16_t C_FAR  = isNight ? (uint16_t)0x2124 : (uint16_t)0x5299;
    uint16_t C_NEAR = isNight ? (uint16_t)0x10A3 : (uint16_t)0x4208;
    int16_t  mOff   = (int16_t)((now / 120) % 240);
    for (int m = 0; m < 3; m++) {
      int16_t mx = (int16_t)((uint16_t)(m * 80 + 240 - (mOff >> 1)) % 240) - 20;
      spr.fillTriangle(mx, ROAD_T, mx + 60, ROAD_T, mx + 30, ROAD_T - 38, C_FAR);
    }
    for (int m = 0; m < 3; m++) {
      int16_t mx = (int16_t)((uint16_t)(m * 80 + 240 - mOff) % 240) - 20;
      spr.fillTriangle(mx, ROAD_T, mx + 60, ROAD_T, mx + 30, ROAD_T - 55, C_NEAR);
      spr.fillTriangle(mx + 23, ROAD_T - 42, mx + 37, ROAD_T - 42, mx + 30, ROAD_T - 55, TFT_WHITE);
    }
  } else if (sanpoSpotIdx == 5) {
    // こうえん: 低い丘（背景）＋疎らなビル（中景）
    uint16_t C_HILL = isNight ? (uint16_t)0x0200 : (uint16_t)0x02A0;
    uint16_t C_BLDG = isNight ? (uint16_t)0x2945 : (uint16_t)0x4A6F;
    int16_t  hOff   = (int16_t)((now / 280) % 240);
    for (int h = 0; h < 3; h++) {
      int16_t hx = (int16_t)((uint16_t)(h * 80 + 240 - hOff) % 240) - 10;
      spr.fillTriangle(hx, ROAD_T, hx + 60, ROAD_T, hx + 30, ROAD_T - 25, C_HILL);
    }
    int16_t  bOff = (int16_t)((now / 200) % 320);
    uint32_t bs   = 0xC0FFEE55u;
    for (int i = 0; i < 5; i++) {
      bs = bs * 1664525u + 1013904223u;
      int16_t bBase = (int16_t)((bs >> 16) % 320);
      bs = bs * 1664525u + 1013904223u;
      int16_t bh = (int16_t)(18 + (bs >> 16) % 20);
      bs = bs * 1664525u + 1013904223u;
      int16_t bw = (int16_t)(11 + (bs >> 16) % 10);
      for (int tile = -1; tile <= 1; tile++) {
        int16_t bx = (int16_t)(bBase + tile * 320 - bOff);
        if (bx + bw > 0 && bx < W)
          spr.fillRect(bx, ROAD_T - bh, bw, bh, C_BLDG);
      }
    }
  } else if (sanpoSpotIdx == 6) {
    // ゆうえんち: 観覧車（回転）＋カラフルなテント
    const int16_t fwX = 186, fwY = ROAD_T - 28, fwR = 20;
    spr.drawCircle(fwX, fwY, fwR, 0x8410);
    spr.fillCircle(fwX, fwY, 3, 0x8410);
    const int8_t cwCos[8] = {20, 14,  0,-14,-20,-14,  0, 14};
    const int8_t cwSin[8] = { 0, 14, 20, 14,  0,-14,-20,-14};
    int cwStep = (int)((now / 80) % 8);
    for (int sp = 0; sp < 4; sp++) {
      int ci = (cwStep + sp * 2) % 8;
      int16_t ex = (int16_t)(fwX + cwCos[ci]);
      int16_t ey = (int16_t)(fwY + cwSin[ci]);
      spr.drawLine(fwX, fwY, ex, ey, 0x8410);
      spr.fillCircle(ex, ey, 3, 0xFB08);
    }
    spr.drawFastVLine(fwX, fwY + fwR, ROAD_T - fwY - fwR, 0x8410);
    spr.fillTriangle( 28, ROAD_T,  72, ROAD_T,  50, ROAD_T - 28, 0xF81F);
    spr.drawTriangle( 28, ROAD_T,  72, ROAD_T,  50, ROAD_T - 28, TFT_BLACK);
    spr.fillTriangle( 80, ROAD_T, 118, ROAD_T,  99, ROAD_T - 22, 0xFFE0);
    spr.drawTriangle( 80, ROAD_T, 118, ROAD_T,  99, ROAD_T - 22, TFT_BLACK);
    spr.fillTriangle(125, ROAD_T, 158, ROAD_T, 141, ROAD_T - 20, 0x07E0);
    spr.drawTriangle(125, ROAD_T, 158, ROAD_T, 141, ROAD_T - 20, TFT_BLACK);
  }

}

// -----------------------------------------------------------------------
// さんぽ画面（背景＋ペット＋進捗バー）
// -----------------------------------------------------------------------
void drawSanpoScreen(uint32_t now) {
  drawSanpoBg(now);
  const int16_t ROAD_B = 102;
  drawPet(spr, sanpoWalkX, ROAD_B - 16, animF, false, false);
  uint32_t done = (now >= sanpoEndMs) ? (uint32_t)SANPO_DURATION
                  : (uint32_t)(SANPO_DURATION - (sanpoEndMs - now));
  int16_t barW = (int16_t)((int32_t)done * (W - 4) / SANPO_DURATION);
  spr.fillRect(2, 2, W - 4, 5, 0x2945);
  spr.fillRect(2, 2, barW,  5, 0x07E0);
}

// -----------------------------------------------------------------------
// さんぽリザルト（部屋画面に重ねるオーバーレイ）
// -----------------------------------------------------------------------
void drawSanpoResult() {
  const uint16_t BG = 0x000F;
  spr.fillRoundRect(40, 46, 160, 42, 3, BG);
  if (sanpoGotTreasure) {
    spr.drawRoundRect(40, 46, 160, 42, 3, 0xFFE0);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0xFFE0, BG);
    spr.drawString("たからもの　ゲット！", 46, 51);
    int tc = 0;
    for (int b = 0; b < 7; b++) if ((treasureBits[sanpoSpotIdx] >> b) & 1) tc++;
    char buf[14];
    snprintf(buf, sizeof(buf), "（%d / 7）", tc);
    spr.setTextColor(TFT_WHITE, BG);
    spr.drawString(buf, 80, 67);
  } else if (sanpoGotSeed) {
    uint16_t sc = SEED_COLORS[sanpoSeedType];
    spr.drawRoundRect(40, 46, 160, 42, 3, sc);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_WHITE, BG);
    spr.drawString("たねを みつけた！", 48, 51);
    spr.setTextColor(sc, BG);
    char buf[24];
    snprintf(buf, sizeof(buf), "「%s」×3", SEED_NAMES[sanpoSeedType]);
    spr.drawString(buf, 52, 67);
  } else {
    spr.drawRoundRect(40, 46, 160, 42, 3, 0x07E0);
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(TFT_WHITE, BG);
    spr.drawString("おさんぽ おわり！", 52, 51);
    char buf[22];
    snprintf(buf, sizeof(buf), "¥%ld もらった！", (long)sanpoReward);
    spr.setTextColor(0xFFE0, BG);
    spr.drawString(buf, 52, 67);
  }
}

// -----------------------------------------------------------------------
// 初回セットアップ画面
// -----------------------------------------------------------------------
void drawSetupScreen() {
  const uint16_t BG = 0x000F;
  spr.fillSprite(BG);

  // タイトル
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  const char* title = "にちじをあわせてね";
  spr.drawString(title, (W - (int16_t)spr.textWidth(title)) / 2, 12);

  // ステップインジケーター（5つ）
  for (int i = 0; i < 5; i++) {
    uint16_t c = (i == (int)setupStep) ? TFT_WHITE : 0x4208;
    spr.fillCircle(W / 2 - 32 + i * 16, 31, 3, c);
  }

  // ステップごとのラベル・値・単位・ヒント
  static const char* labels[] = { "なんねん？", "なんがつ？", "なんにち？", "なんじ？", "なんぷん？" };
  static const char* units[]  = { "ねん", "がつ", "にち", "じ", "ふん" };
  static const char* hints[]  = {
    "BtnB:+1ねん  BtnA:けってい",
    "BtnB:+1がつ  BtnA:けってい",
    "BtnB:+1にち  BtnA:けってい",
    "BtnB:+1じ    BtnA:けってい",
    "BtnB:+1ふん  BtnA:けってい",
  };
  int vals[] = { (int)setupYear, (int)setupMonth, (int)setupDay,
                 (int)setupHour, (int)setupMin };

  spr.setTextColor(0x528A, BG);
  spr.drawString(labels[setupStep], (W - (int16_t)spr.textWidth(labels[setupStep])) / 2, 44);

  char numBuf[6];
  snprintf(numBuf, sizeof(numBuf), "%d", vals[setupStep]);

  spr.setFont(&fonts::Font4);
  int16_t nw = (int16_t)spr.textWidth(numBuf);
  spr.setFont(&fonts::efontJA_12);
  int16_t uw = (int16_t)spr.textWidth(units[setupStep]);
  int16_t startX = (W - (nw + 6 + uw)) / 2;

  spr.setFont(&fonts::Font4);
  spr.setTextColor(TFT_WHITE, BG);
  spr.drawString(numBuf, startX, 60);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xC618, BG);
  spr.drawString(units[setupStep], startX + nw + 6, 74);

  // 操作説明
  spr.setTextColor(0x528A, BG);
  spr.drawString(hints[setupStep], (W - (int16_t)spr.textWidth(hints[setupStep])) / 2, H - 14);
}

// -----------------------------------------------------------------------
// 全体描画
// -----------------------------------------------------------------------
// -----------------------------------------------------------------------
// 野菜買取画面
// -----------------------------------------------------------------------
void drawBuyoutScreen() {
  const uint16_t BG      = 0x0820;  // 暗い緑
  const uint16_t BG_WALL = 0x2945;
  const uint16_t BG_FLR  = 0xAEFC;
  const int16_t  LIST_Y  = MENU_H;   // 14: メニューバー下から
  const int16_t  WALL_Y  = 99;       // shop画面に合わせた区切り
  const int16_t  FLR_Y   = 125;
  const int16_t  ROW_H   = 17;       // (99-14)/5 = 17
  const int8_t   VISIBLE = 5;

  // ヘッダーバー
  const uint16_t HDR = 0x0340;  // 濃い緑
  spr.fillRect(0, 0, W, LIST_Y, HDR);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, HDR);
  const char* hdr = "野菜買取マン";
  spr.drawString(hdr, (W - (int16_t)spr.textWidth(hdr)) / 2, 1);
  char wbuf[16]; snprintf(wbuf, sizeof(wbuf), "¥%ld", (long)wallet);
  spr.drawString(wbuf, W - (int16_t)spr.textWidth(wbuf) - 4, 1);

  // 背景（上下分割）
  spr.fillRect(0, LIST_Y, W, WALL_Y - LIST_Y, BG);
  spr.fillRect(0, WALL_Y, W, FLR_Y - WALL_Y, BG_WALL);
  spr.fillRect(0, FLR_Y,  W, H - FLR_Y, BG_FLR);
  spr.drawFastHLine(0, WALL_Y, W, 0x7BEF);

  // 売れるアイテムリスト構築
  struct BuyItem { bool isSeed; uint8_t idx; };
  BuyItem items[18]; int cnt = 0;
  for (int i = 0; i < 9; i++) if (seedStock[i] > 0) { items[cnt++] = {true, (uint8_t)i}; }
  for (int i = 0; i < 9; i++) if (farmFruits[i] > 0) { items[cnt++] = {false, (uint8_t)i}; }

  if (cnt == 0) {
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x528A, BG);
    const char* msg = "うるものがない";
    spr.drawString(msg, (W - (int16_t)spr.textWidth(msg)) / 2, LIST_Y + 35);
  } else {
    for (int i = buyoutScroll; i < cnt && i < buyoutScroll + VISIBLE; i++) {
      int16_t row = i - buyoutScroll;
      int16_t iy  = LIST_Y + row * ROW_H;
      bool    sel = (i == buyoutCursor);
      uint16_t rbg = sel ? (uint16_t)0x0B40 : BG;
      if (sel) spr.fillRect(2, iy, W - 4, ROW_H, rbg);
      if (sel) spr.fillTriangle(6, iy + 4, 6, iy + 13, 13, iy + 9, 0xFFE0);

      const BuyItem& it = items[i];
      uint16_t iconC = SEED_COLORS[it.idx];
      int16_t  icy   = iy + ROW_H / 2;
      int16_t  ty    = iy + (ROW_H - 12) / 2;

      spr.fillCircle(20, icy, it.isSeed ? 4 : 5, iconC);
      spr.drawCircle(20, icy, it.isSeed ? 4 : 5, TFT_BLACK);
      spr.setFont(&fonts::efontJA_12);
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);

      if (it.isSeed) {
        char buf[32]; snprintf(buf, sizeof(buf), "たね:%s", SEED_NAMES[it.idx]);
        spr.drawString(buf, 30, ty);
        spr.setFont(&fonts::Font0);
        char stk[6]; snprintf(stk, sizeof(stk), "x%d", (int)seedStock[it.idx]);
        spr.setTextColor(sel ? (uint16_t)0x07E0 : (uint16_t)0xAD75, rbg);
        spr.drawString(stk, 155, icy - 3);
        spr.setFont(&fonts::efontJA_12);
        spr.setTextColor(0xFFE0, rbg);
        char price[8]; snprintf(price, sizeof(price), "¥%d", (int)SEED_SELL_PRICE[it.idx]);
        spr.drawString(price, 178, ty);
      } else {
        spr.drawString(FRUIT_NAMES[it.idx], 30, ty);
        spr.setFont(&fonts::Font0);
        char stk[6]; snprintf(stk, sizeof(stk), "x%d", (int)farmFruits[it.idx]);
        spr.setTextColor(sel ? (uint16_t)0x07E0 : (uint16_t)0xAD75, rbg);
        spr.drawString(stk, 155, icy - 3);
        spr.setFont(&fonts::efontJA_12);
        spr.setTextColor(0xFFE0, rbg);
        char price[8]; snprintf(price, sizeof(price), "¥%d", (int)FRUIT_SELL_PRICE[it.idx]);
        spr.drawString(price, 178, ty);
      }
    }
    // スクロールインジケータ（左端）
    if (cnt > VISIBLE) {
      if (buyoutScroll > 0)
        spr.fillTriangle(4, LIST_Y + 6, 8, LIST_Y, 0, LIST_Y, 0x528A);
      if (buyoutScroll + VISIBLE < cnt)
        spr.fillTriangle(4, WALL_Y - 6, 8, WALL_Y, 0, WALL_Y, 0x528A);
    }
  }


  // キャラクター（リストの上に重なって描画、z順が上）
  drawShopPet(175, H, animF);
  drawBuyer(212, H, animF, false);
}

// -----------------------------------------------------------------------
// 取引画面
// -----------------------------------------------------------------------
void drawTradeScreen() {
  const uint16_t BG      = 0x0010;   // 濃い紺
  const uint16_t BG_WALL = 0x2945;
  const uint16_t BG_FLR  = 0xAEFC;
  const uint16_t HDR     = 0x2945;   // ヘッダー色
  const int16_t  LIST_Y  = MENU_H;   // 14
  const int16_t  WALL_Y  = 100;
  const int16_t  FLR_Y   = 125;
  const int16_t  CARD_H  = 43;

  // ヘッダーバー
  spr.fillRect(0, 0, W, LIST_Y, HDR);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFCC0, HDR);
  const char* hdr = "取引マン";
  spr.drawString(hdr, (W - (int16_t)spr.textWidth(hdr)) / 2, 1);

  // 背景（上下分割）
  spr.fillRect(0, LIST_Y, W, WALL_Y - LIST_Y, BG);
  spr.fillRect(0, WALL_Y, W, FLR_Y - WALL_Y, BG_WALL);
  spr.fillRect(0, FLR_Y,  W, H - FLR_Y, BG_FLR);
  spr.drawFastHLine(0, WALL_Y, W, 0x7BEF);

  for (int i = 0; i < 2; i++) {
    const TradeOffer& offer = TRADE_OFFERS[currentTradeOffers[i]];
    bool canAfford = (farmFruits[offer.fruitIdx] >= (int)offer.fruitCost);
    if (offer.fruit2Idx >= 0) canAfford = canAfford && (farmFruits[offer.fruit2Idx] >= (int)offer.fruit2Cost);
    bool alreadyOwned;
    if      (offer.rewardType == 0) alreadyOwned = ownedHat[offer.rewardIdx];
    else if (offer.rewardType == 1) alreadyOwned = ownedBody[offer.rewardIdx];
    else                            alreadyOwned = ownedSpray[offer.rewardIdx];
    bool available = canAfford && !alreadyOwned;

    int16_t  iy    = LIST_Y + i * (CARD_H + 1);
    uint16_t rowBg = (tradeCursor == i) ? (uint16_t)0x2945 : BG;
    uint16_t rowBd = (tradeCursor == i) ? TFT_WHITE : (uint16_t)0x4208;
    uint16_t textC = available ? TFT_WHITE : (uint16_t)0x4208;

    spr.fillRoundRect(2, iy, W - 4, CARD_H, 3, rowBg);
    spr.drawRoundRect(2, iy, W - 4, CARD_H, 3, rowBd);

    if (tradeCursor == i)
      spr.fillTriangle(8, iy + 16, 8, iy + 24, 15, iy + 20, 0xFFE0);

    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(textC, rowBg);

    if (offer.fruit2Idx >= 0) {
      char line1[32], line2[32], line3[32];
      snprintf(line1, sizeof(line1), "%s×%d +", FRUIT_NAMES[offer.fruitIdx], (int)offer.fruitCost);
      snprintf(line2, sizeof(line2), "%s×%d", FRUIT_NAMES[offer.fruit2Idx], (int)offer.fruit2Cost);
      snprintf(line3, sizeof(line3), "→%sスプレー", SPRAY_NAMES[offer.rewardIdx]);
      spr.drawString(line1, 20, iy + 4);
      spr.drawString(line2, 20, iy + 15);
      spr.drawString(line3, 20, iy + 27);
    } else {
      char line1[40], line2[40];
      snprintf(line1, sizeof(line1), "%s×%d", FRUIT_NAMES[offer.fruitIdx], (int)offer.fruitCost);
      if (offer.rewardType == 0)
        snprintf(line2, sizeof(line2), "→%s", HAT_NAMES[offer.rewardIdx]);
      else if (offer.rewardType == 1)
        snprintf(line2, sizeof(line2), "→%s", BODY_ACC_NAMES[offer.rewardIdx]);
      else
        snprintf(line2, sizeof(line2), "→%sスプレー", SPRAY_NAMES[offer.rewardIdx]);
      spr.drawString(line1, 20, iy + 11);
      spr.drawString(line2, 20, iy + 24);
    }

    // 状態テキスト（右端・縦中央）
    const char* statusTxt;
    uint16_t    statusC;
    if (alreadyOwned)       { statusTxt = "もってる";   statusC = TFT_WHITE; }
    else if (canAfford)     { statusTxt = "こうかん！"; statusC = 0xFFE0;   }
    else                    { statusTxt = "たりない";   statusC = 0xF800;   }
    spr.setTextColor(statusC, rowBg);
    spr.drawString(statusTxt, W - (int16_t)spr.textWidth(statusTxt) - 8, iy + 17);
  }

  // キャラクター（下部、z順が上）
  drawShopPet(175, H, animF);
  drawTrader(212, H, animF, false);
}

void redraw(uint32_t now) {
  if (isVertical) {
    drawTansanScreen(now);
    spr.pushSprite(0, 0);
    return;
  }

  // セットアップ画面は全画面（メニューバーなし）
  if (appMode == MODE_SETUP) {
    drawSetupScreen();
    spr.pushSprite(0, 0);
    return;
  }

  // Day25: 待ち受け画面は全画面（メニューバーなし）
  if (appMode == MODE_STANDBY) {
    drawStandbyScreen();
    spr.pushSprite(0, 0);
    return;
  }

  // Day30: ？？？ひみつスポットのエンディング演出は全画面（メニューバーなし）
  if (appMode == MODE_SECRET_ENDING) {
    drawSecretEndingScreen(now);
    spr.pushSprite(0, 0);
    return;
  }

  // Day30: ？？？洞窟内（2回目以降）も全画面（メニューバーなし）
  if (appMode == MODE_SECRET_CAVE) {
    drawSecretCaveScreen(now);
    spr.pushSprite(0, 0);
    return;
  }

  // さんぽ中・さんぽイベント中は全画面
  {
    bool isSanpoScreen = (appMode == MODE_SANPO ||
                          appMode == MODE_SANPO_EVENT_ALERT     ||
                          appMode == MODE_SANPO_EVENT_CHOICE    ||
                          appMode == MODE_SANPO_EVENT_MASH      ||
                          appMode == MODE_SANPO_EVENT_SEED      ||
                          appMode == MODE_SANPO_EVENT_SHOP      ||
                          appMode == MODE_SANPO_EVENT_FRUITGAME ||
                          appMode == MODE_SANPO_EVENT_URCHIN    ||
                          appMode == MODE_SANPO_EVENT_TRADERQ   ||
                          appMode == MODE_SANPO_EVENT_TRADE2    ||
                          appMode == MODE_SANPO_EVENT_INEKARI   ||
                          appMode == MODE_SANPO_EVENT_RESULT);
    if (isSanpoScreen) {
      if (appMode == MODE_SANPO) {
        drawSanpoScreen(now);
      } else {
        drawSanpoBg(now);
        drawSanpoEventOverlay(now);
      }
      spr.pushSprite(0, 0);
      return;
    }
  }

  // 種選択画面
  if (appMode == MODE_SEED_SELECT) {
    drawSeedSelectScreen();
    spr.pushSprite(0, 0);
    return;
  }

  // 朝刊は屋外シーンの上半分にオーバーレイ
  if (appMode == MODE_NEWSPAPER) {
    drawOutside();
    drawPet(spr, (int16_t)petFX, (int16_t)petFY, animF, false, petMode == IDLING);
    drawNewspaperScreen(now);
    spr.pushSprite(0, 0);
    return;
  }

  // コインあつめゲーム中はメニューバーを非表示
  bool coinGameActive = (appMode == MODE_GAME && activeGame == 0 && (gameRunning || gameOver));
  if (menuVisible && !coinGameActive && appMode != MODE_FURN && appMode != MODE_FURN_CAT) drawMenuBar();

  if (appMode == MODE_SANPO_MAP) {
    drawSanpoMapScreen();
  } else if (appMode == MODE_ZUKAN) {
    drawZukanScreen();
  } else if (appMode == MODE_ZUKAN_TREASURE) {
    drawZukanTreasureScreen();
  } else if (appMode == MODE_ZUKAN_MAP) {
    drawZukanMapScreen();
  } else if (appMode == MODE_ZUKAN_DETAIL) {
    drawZukanDetailScreen();
  } else if (appMode == MODE_ZUKAN_SEED) {
    drawZukanSeedScreen();
  } else if (appMode == MODE_ZUKAN_FRUIT) {
    drawZukanFruitScreen();
  } else if (appMode == MODE_ZUKAN_KIGAE) {
    drawZukanKigaeScreen();
  } else if (appMode == MODE_ZUKAN_KIGAE_LIST) {
    drawZukanKigaeListScreen();
  } else if (appMode == MODE_ZUKAN_FURN) {
    drawZukanFurnScreen();
  } else if (appMode == MODE_ZUKAN_FURN_LIST) {
    drawZukanFurnListScreen();
  } else if (appMode == MODE_ZUKAN_TROPHY) {
    drawZukanTrophyScreen();
  } else if (appMode == MODE_SANPO_PREP) {
    drawSanpoIdleScreen();
  } else if (appMode == MODE_SETTINGS) {
    drawSettingsScreen();
  } else if (appMode == MODE_SHOP_TOP) {
    drawShopTopScreen();
  } else if (appMode == MODE_SHOP_SUB) {
    drawShopSubScreen();
  } else if (appMode == MODE_SHOP) {
    drawShopScreen();
  } else if (appMode == MODE_KIGAE) {
    drawKigaeScreen();
  } else if (appMode == MODE_KIGAE_COLOR) {
    drawKigaeColorScreen();
  } else if (appMode == MODE_KIGAE_HAT) {
    drawKigaeHatScreen();
  } else if (appMode == MODE_KIGAE_BODY) {
    drawKigaeBodyScreen();
  } else if (appMode == MODE_KIGAE_OMAMORI) {
    drawKigaeOmamoriScreen();
  } else if (appMode == MODE_STORAGE) {
    drawStorageScreen();
  } else if (appMode == MODE_STORAGE_SEED) {
    drawStorageSeedScreen();
  } else if (appMode == MODE_STORAGE_FRUIT) {
    drawStorageFruitScreen();
  } else if (appMode == MODE_FURN) {
    drawFurnScreen();
  } else if (appMode == MODE_TRADE) {
    drawTradeScreen();
  } else if (appMode == MODE_BUYOUT) {
    drawBuyoutScreen();
  } else if (appMode == MODE_SELECT) {
    drawSelectScreen();
  } else if (appMode == MODE_GAME) {
    if (gameRunning || gameOver) {
      if (activeGame == 3) {
        drawOhanaScreen();
      } else if (activeGame == 2) {
        drawHarvestScreen(now);
        if (gameOver) drawHarvestOverlay();
      } else {
        drawGameScreen(now);
        if (gameOver) drawGameOverOverlay();
      }
    } else {
      drawRoom();
      if (newsUnread)    drawNewsBubble(3, 33);
      if (traderPresent) drawTraderBubble(22, 33);
      if (buyerPresent)  drawBuyerBubble(41, 33);
      if (isSetsubunDayNow()) drawOniBubble(60, 33);
      drawPet(spr, (int16_t)petFX, (int16_t)petFY, animF, false, petMode == IDLING);
    }
  } else if (appMode == MODE_OUTSIDE || appMode == MODE_OUTSIDE_DOOR ||
             appMode == MODE_OUTSIDE_POST || appMode == MODE_OUTSIDE_HATA ||
             appMode == MODE_OUTSIDE_TRADER || appMode == MODE_OUTSIDE_BUYER ||
             appMode == MODE_OUTSIDE_ONI || appMode == MODE_HATA_EIYOU) {
    drawOutside();
    if (newsUnread) drawNewsBubble(160, 57);   // ポストの上
    bool hasSpeech = (currentSpeech != nullptr) && (millis() < speechEnd);
    if (!hasSpeech) currentSpeech = nullptr;
    drawPet(spr, (int16_t)petFX, (int16_t)petFY, animF, hasSpeech, petMode == IDLING);
    if (hasSpeech) drawBubbleBox(spr, (int16_t)petFX, (int16_t)petFY, currentSpeech);
    if (appMode == MODE_HATA_EIYOU) drawEiyouzaiPrompt();
    if (sanpoResultEnd > 0) {
      if (now < sanpoResultEnd) drawSanpoResult();
      else                      sanpoResultEnd = 0;
    }
  } else {  // MODE_HOME, MODE_SETTINGS_IDLE, MODE_SANPO_IDLE, etc.
    drawRoom();
    if (appMode == MODE_DOOR_IDLE)  drawDoorArrow();
    if (appMode == MODE_FURN_CAT)   drawFurnHighlights(furnCursor, 0);
    if (newsUnread)    drawNewsBubble(3, 33);
    if (traderPresent) drawTraderBubble(22, 33);
    if (buyerPresent)  drawBuyerBubble(41, 33);  // 緑バブル
    if (isSetsubunDayNow()) drawOniBubble(60, 33);  // 節分（2/3）のみ
    bool hasSpeech = (currentSpeech != nullptr) && (millis() < speechEnd);
    if (!hasSpeech) currentSpeech = nullptr;
    drawPet(spr, (int16_t)petFX, (int16_t)petFY, animF, hasSpeech, petMode == IDLING);
    if (hasSpeech) drawBubbleBox(spr, (int16_t)petFX, (int16_t)petFY, currentSpeech);
    // さんぽリザルト表示
    if (sanpoResultEnd > 0) {
      if (now < sanpoResultEnd) drawSanpoResult();
      else                      sanpoResultEnd = 0;
    }
  }

  spr.pushSprite(0, 0);
}
