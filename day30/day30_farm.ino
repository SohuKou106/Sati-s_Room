// 畑システム（種データ・描画・種選択画面）
// NUM_SEEDS は day16.ino で定義（9種）

const char*    SEED_NAMES[NUM_SEEDS]  = {
  "トマト", "にんじん",                                          // 0-1: おみせで購入可
  "きのこ", "わかめ", "むぎ", "ハーブ", "ブルーベリー", "いちご", "さくらんぼ" // 2-8: マップ専用
};
const char*    FRUIT_NAMES[NUM_SEEDS] = {
  "トマト", "にんじん",
  "きのこ", "わかめ", "むぎ", "ハーブ", "ブルーベリー", "いちご", "さくらんぼ"
};
const uint16_t SEED_COLORS[NUM_SEEDS] = {
  0xF800, 0xFD20,                                              // 赤・橙
  0xA145, 0x0380, 0xFFE0, 0x07E0, 0x3019, 0xF81F, 0xD800    // 茶・海藻緑・金・緑・紺・ピンク・深赤
};

// RTC時刻を2020年元旦からの経過時間（時間単位）に変換
uint32_t absHours(uint16_t y, uint8_t mo, uint8_t d, uint8_t h) {
  static const uint8_t DIM[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  uint32_t days = (uint32_t)(y - 2020) * 365;
  for (int i = 1; i < mo; i++) days += DIM[i];
  days += (uint32_t)(d - 1);
  return days * 24 + h;
}

// 畑プロットの座標（drawFarmPlot / drawEiyouzaiPrompt で共用）
#define FARM_FX 35
#define FARM_FY 88
#define FARM_FW 72
#define FARM_FH 14

// 畑プロット描画（選択状態の黄色ハイライト含む）
void drawFarmPlot(bool selected) {
  const int16_t  FX = FARM_FX, FY = FARM_FY, FW = FARM_FW, FH = FARM_FH;
  const uint16_t SOIL   = soilWet ? (uint16_t)0x4140 : (uint16_t)0x6260;
  const uint16_t FURROW = soilWet ? (uint16_t)0x2101 : (uint16_t)0x4140;
  const uint16_t GREEN  = 0x04A0;
  const uint16_t DARK   = 0x2101;

  spr.fillRect(FX, FY, FW, FH, SOIL);
  spr.drawRect(FX, FY, FW, FH, DARK);
  spr.drawFastHLine(FX + 1, FY + 4, FW - 2, FURROW);
  spr.drawFastHLine(FX + 1, FY + 9, FW - 2, FURROW);

  const int16_t PX3[3] = { (int16_t)(FX + 13), (int16_t)(FX + 36), (int16_t)(FX + 59) };
  const int16_t TOP = FY - 1;

  for (int i = 0; i < 3; i++) {
    if (farmState == 1) {
      spr.fillEllipse(PX3[i], TOP + 1, 3, 2, 0x4A49);
    } else if (farmState == 2) {
      spr.drawFastVLine(PX3[i], TOP - 6, 7, GREEN);
      spr.drawLine(PX3[i], TOP - 3, PX3[i] - 3, TOP - 6, GREEN);
      spr.drawLine(PX3[i], TOP - 3, PX3[i] + 3, TOP - 6, GREEN);
    } else if (farmState == 3) {
      spr.drawFastVLine(PX3[i], TOP - 10, 11, GREEN);
      spr.fillCircle(PX3[i], TOP - 11, 3, 0xFFE0);
      spr.drawCircle(PX3[i], TOP - 11, 3, 0x8400);
    } else if (farmState == 4) {
      uint16_t fc = SEED_COLORS[farmSeedType];
      spr.drawFastVLine(PX3[i], TOP - 13, 14, GREEN);
      spr.fillCircle(PX3[i], TOP - 14, 4, fc);
      spr.drawCircle(PX3[i], TOP - 14, 4, DARK);
    }
  }

  uint16_t hlCol = 0xFFE0;
  if (selected) {
    spr.drawRect(FX - 2, FY - 2, FW + 4, FH + 4, hlCol);
    spr.drawRect(FX - 3, FY - 3, FW + 6, FH + 6, hlCol);
  }
}

// -----------------------------------------------------------------------
// えいようざい つかう？ 吹き出し（畑の上、MODE_HATA_EIYOU専用）
// -----------------------------------------------------------------------
void drawEiyouzaiPrompt() {
  const int16_t cx = FARM_FX + FARM_FW / 2;
  const int16_t bw = 170, bh = 34;
  int16_t bx = constrain((int16_t)(cx - bw / 2), 2, (int16_t)(W - bw - 2));
  int16_t by = FARM_FY - 8 - bh;

  spr.fillRect(bx, by, bw, bh, TFT_WHITE);
  spr.drawRect(bx, by, bw, bh, TFT_BLACK);
  int16_t tx = constrain(cx, (int16_t)(bx + 4), (int16_t)(bx + bw - 5));
  spr.fillTriangle(tx - 3, by + bh, tx + 3, by + bh, tx, by + bh + 5, TFT_WHITE);
  spr.drawLine(tx - 3, by + bh, tx, by + bh + 5, TFT_BLACK);
  spr.drawLine(tx + 3, by + bh, tx, by + bh + 5, TFT_BLACK);
  spr.drawFastHLine(tx - 2, by + bh, 5, TFT_WHITE);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_BLACK, TFT_WHITE);
  char buf[40];
  snprintf(buf, sizeof(buf), "えいようざい つかう？(1/%d)", (int)eiyouzaiCount);
  spr.drawString(buf, bx + 4, by + 3);

  const int16_t optY = by + 18;
  const int16_t optW = (bw - 10) / 2;

  bool     useSel = (eiyouzaiCursor == 0);
  uint16_t bg0    = useSel ? (uint16_t)0x2945 : (uint16_t)TFT_WHITE;
  uint16_t fg0    = useSel ? (uint16_t)TFT_WHITE : (uint16_t)TFT_BLACK;
  spr.fillRect(bx + 4, optY, optW, 13, bg0);
  spr.drawRect(bx + 4, optY, optW, 13, TFT_BLACK);
  spr.setTextColor(fg0, bg0);
  spr.drawString("つかう", bx + 4 + (optW - (int16_t)spr.textWidth("つかう")) / 2, optY + 1);

  bool     noSel = (eiyouzaiCursor == 1);
  uint16_t bg1   = noSel ? (uint16_t)0x2945 : (uint16_t)TFT_WHITE;
  uint16_t fg1   = noSel ? (uint16_t)TFT_WHITE : (uint16_t)TFT_BLACK;
  int16_t  ox    = bx + 6 + optW;
  spr.fillRect(ox, optY, optW, 13, bg1);
  spr.drawRect(ox, optY, optW, 13, TFT_BLACK);
  spr.setTextColor(fg1, bg1);
  spr.drawString("つかわない", ox + (optW - (int16_t)spr.textWidth("つかわない")) / 2, optY + 1);
}

// 種選択画面（9種・5行スクロール対応）
void drawSeedSelectScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, 0, W, H, BG);

  spr.fillRect(0, 0, W, 14, TFT_BLACK);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, TFT_BLACK);
  const char* ttl = "たねをえらぼう";
  spr.drawString(ttl, (W - (int16_t)spr.textWidth(ttl)) / 2, 1);

  int totalStock = 0;
  for (int i = 0; i < NUM_SEEDS; i++) totalStock += (int)seedStock[i];

  if (totalStock == 0) {
    spr.setFont(&fonts::efontJA_12);
    spr.setTextColor(0x528A, BG);
    const char* msg1 = "たねがない！";
    const char* msg2 = "おみせで かってね";
    spr.drawString(msg1, (W - (int16_t)spr.textWidth(msg1)) / 2, 40);
    spr.setTextColor(0x4208, BG);
    spr.drawString(msg2, (W - (int16_t)spr.textWidth(msg2)) / 2, 58);
    spr.setFont(&fonts::Font2);
    spr.setTextColor(0x528A, BG);
    spr.drawString("holdB:back", (W - (int16_t)spr.textWidth("holdB:back")) / 2, H - 12);
    return;
  }

  const int16_t ROW_H   = 22;
  const int16_t VISIBLE = 5;
  const int16_t LIST_Y  = 15;

  for (int row = 0; row < VISIBLE; row++) {
    int i = seedSelectScroll + row;
    if (i >= NUM_SEEDS) break;

    int16_t  ry      = LIST_Y + row * ROW_H;
    bool     sel     = (i == seedSelectIdx);
    bool     noStock = (seedStock[i] == 0);
    uint16_t rbg     = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(0, ry, W - 3, ROW_H, rbg);

    uint16_t iconC = noStock ? (uint16_t)0x4208 : SEED_COLORS[i];
    spr.fillCircle(14, ry + ROW_H / 2, 7, iconC);
    spr.drawCircle(14, ry + ROW_H / 2, 7, noStock ? (uint16_t)0x2945 : TFT_WHITE);

    spr.setFont(&fonts::efontJA_12);
    if (noStock) {
      spr.setTextColor(sel ? (uint16_t)0x8410 : (uint16_t)0x4208, rbg);
    } else {
      spr.setTextColor(sel ? TFT_WHITE : (uint16_t)0xC618, rbg);
    }
    spr.drawString(SEED_NAMES[i], 28, ry + (ROW_H - 12) / 2);

    spr.setFont(&fonts::Font0);
    char stk[6]; snprintf(stk, sizeof(stk), "x%d", (int)seedStock[i]);
    spr.setTextColor(noStock ? (uint16_t)0x4208 : (sel ? (uint16_t)0xFFE0 : (uint16_t)0xAD75), rbg);
    spr.drawString(stk, W - 50, ry + (ROW_H - 6) / 2);

    spr.setTextColor(noStock ? (uint16_t)0x2945 : (sel ? (uint16_t)0x528A : (uint16_t)0x2945), rbg);
    spr.drawString("24h", W - 26, ry + (ROW_H - 6) / 2);
  }

  // スクロールバー
  if (NUM_SEEDS > VISIBLE) {
    const int16_t SBX  = W - 3;
    const int16_t SBH  = VISIBLE * ROW_H;
    const int16_t SBY  = LIST_Y;
    spr.fillRect(SBX, SBY, 3, SBH, 0x2945);
    int16_t tH = (int16_t)(SBH * VISIBLE / NUM_SEEDS);
    int16_t tY = SBY + (int16_t)((int32_t)seedSelectScroll * (SBH - tH) / (NUM_SEEDS - VISIBLE));
    spr.fillRect(SBX, tY, 3, tH, 0x528A);
  }

  spr.setFont(&fonts::Font2);
  spr.setTextColor(0x528A, BG);
  spr.drawString("B:next  A:plant  holdB:back", 4, H - 12);
}
