// 家具バリアント描画・かぐ選択画面
// NUM_FURN_CAT, NUM_FURN_VAR, FURN_SHOP_PRICES は day23.ino で定義

const char* FURN_CAT_NAMES[NUM_FURN_CAT] = {
  "ライト", "ドア", "ラグ", "サッシ", "時計", "その他家具", "かべかけ", "床", "かべがみ"
};
const char* FURN_VAR_NAMES[NUM_FURN_CAT][NUM_FURN_VAR_MAX] = {
  { "丸型",        "ペンダント",      "シャンデリア",    "ちょうちん",   "ダウンライト", "スポットライト", ""             },
  { "ウッド",      "ホワイト",        "ネイビー",        "ブラック",     "ピンク",       "ゴージャスなドア", ""           },
  { "ワインレッド","ブルー",          "グリーン",        "もこもこピンク","グレーしかく", "ベージュしかく", ""             },
  { "ホワイト",    "ウッド",          "ブラック",        "メタル",       "ゴールデン",   "ワインレッド",   ""             },
  { "デジタル緑",  "デジタル赤",      "アナログ黒",      "デジタルモノクロ", "アナログ白", "アナログピンク", "アナログ青" },
  { "本棚",        "テレビ",          "冷蔵庫",          "扇風機",       "たる",         "アクアリウム",   ""             },
  { "なし",        "ポスター",        "カレンダー",      "かべかけTV",   "テラリウム",   "かばん",         "セカンドまど" },
  { "デフォルト",  "ウッドフロア",    "ブルータイル",    "きんみらい",   "ホワイトウッド","打ちっぱなし",   ""             },
  { "デフォルト",  "ストライプ",      "パステルピンク",  "ドット",       "ベージュ",     "打ちっぱなし",   ""             },
};

// ownedFurn インデックス計算（day28.ino setup()で算出するfurnOwnOffset[]を使用）
int furnOwnedIdx(int cat, int var) {
  return furnOwnOffset[cat] + (var - 1);
}

// ======== ライト (category 0) ========
void drawCeilingLightVariant(int16_t topY, uint8_t variant) {
  int16_t ceilH = BW_T - topY;
  int16_t ly    = topY + ceilH / 2;

  if (variant == 0) {
    if (ceilH < 10) return;
    spr.fillEllipse(120, ly, 14, 4, 0xFFE0);
    spr.drawEllipse(120, ly, 14, 4, TFT_BLACK);
    spr.drawFastVLine(120, topY, ly - 4 - topY, 0x8410);
    return;
  }

  // variant 1以降は天井が狭くても描画
  if (ceilH < 4) ceilH = 4;
  ly = BW_T;  // 透視線の上端に合わせる

  if (variant == 1) {
    // ペンダントライト（細コード＋台形シェード）
    spr.drawFastVLine(120, topY, ly - topY - 4, 0x8410);
    spr.fillTriangle(112, ly, 128, ly, 125, ly - 6, 0xFFE0);
    spr.fillTriangle(115, ly, 125, ly, 120, ly - 5, 0xFEA0);
    spr.drawLine(112, ly, 115, ly - 6, TFT_BLACK);
    spr.drawLine(128, ly, 125, ly - 6, TFT_BLACK);
    spr.drawFastHLine(112, ly, 17, TFT_BLACK);
  } else if (variant == 2) {
    // シャンデリア（本体楕円＋左右アーム先端ランプ）
    spr.drawFastVLine(120, topY, ly - topY - 3, 0x8410);
    spr.fillEllipse(120, ly - 1, 14, 3, 0xFFE0);
    spr.drawEllipse(120, ly - 1, 14, 3, TFT_BLACK);
    // 左右アーム
    spr.drawLine(106, ly - 1, 103, ly + 5, 0x8410);
    spr.drawLine(134, ly - 1, 137, ly + 5, 0x8410);
    spr.fillCircle(103, ly + 5, 2, 0xFFE0);
    spr.fillCircle(137, ly + 5, 2, 0xFFE0);
    spr.drawCircle(103, ly + 5, 2, TFT_BLACK);
    spr.drawCircle(137, ly + 5, 2, TFT_BLACK);
    // 中央下飾り
    spr.fillCircle(120, ly + 3, 2, 0xFEA0);
    spr.drawCircle(120, ly + 3, 2, TFT_BLACK);
  } else if (variant == 3) {
    // ちょうちん（提灯：コード＋丸みのある縦長カプセル＋横リブ）
    spr.drawFastVLine(120, topY, ly - topY - 8, 0x8410);
    spr.fillRoundRect(112, ly - 8, 16, 16, 6, 0xF800);
    spr.drawRoundRect(112, ly - 8, 16, 16, 6, 0x8000);
    spr.drawFastHLine(113, ly - 3, 14, 0x8000);
    spr.drawFastHLine(113, ly + 1, 14, 0x8000);
    spr.fillRect(118, ly - 10, 4, 2, 0x4208);
    spr.fillRect(118, ly + 8,  4, 2, 0x4208);
  } else if (variant == 4) {
    // ダウンライト（天井に直付け、コードなし）
    spr.fillCircle(120, ly + 1, 8, 0xC618);
    spr.drawCircle(120, ly + 1, 8, 0x4208);
    spr.fillCircle(120, ly + 1, 4, 0xFFFF);
  } else {
    // スポットライト（角度のついた小型筒＋光のビーム）
    spr.fillTriangle(110, ly + 10, 130, ly + 10, 120, ly + 26, 0xFFE0);
    spr.fillRect(112, ly, 16, 8, 0x4208);
    spr.drawRect(112, ly, 16, 8, TFT_BLACK);
    spr.fillEllipse(120, ly + 4, 6, 3, 0xFFFF);
  }
}

// ======== ドア (category 1) ========
void doorColors(uint8_t variant, uint16_t& C_WOOD, uint16_t& C_DARK) {
  switch (variant) {
    case 1: C_WOOD = TFT_WHITE; C_DARK = 0x6B4D; break;          // ホワイト
    case 2: C_WOOD = 0x000F;    C_DARK = 0x0008; break;          // ネイビー
    case 3: C_WOOD = 0x18C3;    C_DARK = 0x0000; break;          // ブラック
    case 4: C_WOOD = 0xFB9A;    C_DARK = 0xF818; break;          // ピンク
    case 5: C_WOOD = 0xFEA0;    C_DARK = 0x8000; break;          // ゴージャスなドア（ゴールド）
    default: C_WOOD = 0xC508;   C_DARK = 0x7A03; break;          // ウッド
  }
}

void drawDoorLeftVariant(uint8_t variant) {
  uint16_t C_WOOD, C_DARK;
  doorColors(variant, C_WOOD, C_DARK);

  int16_t blX=8,  blY=128;
  int16_t brX=32, brY=110;
  int16_t trX=32, trY=49;
  int16_t tlX=8,  tlY=54;

  spr.fillTriangle(blX, blY, brX, brY, trX, trY, C_WOOD);
  spr.fillTriangle(blX, blY, trX, trY, tlX, tlY, C_WOOD);
  spr.drawLine(blX, blY, brX, brY, C_DARK);
  spr.drawLine(brX, brY, trX, trY, C_DARK);
  spr.drawLine(trX, trY, tlX, tlY, C_DARK);
  spr.drawLine(tlX, tlY, blX, blY, C_DARK);
  if (variant == 5) spr.drawRoundRect(13, 64, 14, 35, 2, C_DARK);  // ゴージャス：装飾パネル
  spr.fillCircle(29, 93, 2, 0xFE60);
  spr.drawCircle(29, 93, 2, C_DARK);
}

// 屋外ドア（drawOutside内で使用）
void drawOutsideDoorVariant(int16_t DX, int16_t DY, int16_t DW, int16_t DH, uint8_t variant) {
  uint16_t C_WOOD, C_DARK;
  doorColors(variant, C_WOOD, C_DARK);

  spr.fillRect(DX, DY, DW, DH, C_WOOD);
  spr.drawRect(DX, DY, DW, DH, C_DARK);
  spr.drawRect(DX + 2, DY + 3,  DW - 4, DH / 2 - 6, C_DARK);
  spr.drawRect(DX + 2, DY + DH / 2 - 1, DW - 4, DH / 2 - 3, C_DARK);
  if (variant == 5) spr.drawRect(DX + 5, DY + 5, DW - 10, DH - 10, C_DARK);
  spr.fillCircle(DX + DW - 4, DY + DH / 2, 2, 0xFE60);
  spr.drawCircle(DX + DW - 4, DY + DH / 2, 2, C_DARK);
  spr.drawRect(DX - 2, DY - 1, DW + 4, DH + 1, C_DARK);
}

// ======== ラグ (category 2) ========
void drawRugVariant(uint8_t variant) {
  if (variant == 3) {
    // もこもこピンク（円形・縁にふわふわドット）
    const uint16_t C_RUG = 0xFDDF;
    spr.fillEllipse(110, 112, 48, 10, C_RUG);
    spr.drawEllipse(110, 112, 48, 10, 0xFB9A);
    for (int i = 0; i < 10; i++) {
      float   a  = i * 6.2832f / 10;
      int16_t px = 110 + (int16_t)(48 * cosf(a));
      int16_t py = 112 + (int16_t)(10 * sinf(a));
      spr.fillCircle(px, py, 3, C_RUG);
    }
    return;
  }
  if (variant == 4 || variant == 5) {
    // グレーしかく／ベージュしかく（四角形）
    uint16_t C = (variant == 4) ? (uint16_t)0x8410 : (uint16_t)0xDEFB;
    spr.fillRect(70, 101, 80, 22, C);
    spr.drawRect(70, 101, 80, 22, 0x4208);
    return;
  }

  uint16_t C_RUG, C_EDGE, C_RING;
  if (variant == 1) {
    C_RUG = 0x001F; C_EDGE = 0x0010; C_RING = TFT_WHITE;
  } else if (variant == 2) {
    C_RUG = 0x0560; C_EDGE = 0x0300; C_RING = 0xFFE0;
  } else {
    C_RUG = 0xB000; C_EDGE = 0x8000; C_RING = 0xFCC0;
  }
  spr.fillEllipse(110, 112, 55, 11, C_RUG);
  spr.drawEllipse(110, 112, 55, 11, C_EDGE);
  spr.drawEllipse(110, 112, 46,  8, C_RING);
}

// ======== 窓/サッシ (category 3) ========
void drawWindowVariant(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t variant) {
  bool isDay     = (currentHour >= 6  && currentHour < 17);
  bool isEvening = (currentHour >= 17 && currentHour < 19);
  bool isNight   = (!isDay && !isEvening);

  uint16_t C_SKY  = isDay ? 0x867D : isEvening ? 0xFCA0 : 0x0010;
  uint16_t C_SASH;
  switch (variant) {
    case 1:  C_SASH = 0xC508; break;  // ウッド
    case 2:  C_SASH = 0x2104; break;  // ブラック
    case 3:  C_SASH = 0xC618; break;  // メタル
    case 4:  C_SASH = 0xFEA0; break;  // ゴールデン
    case 5:  C_SASH = 0xB000; break;  // ワインレッド
    default: C_SASH = TFT_WHITE; break;  // ホワイト
  }
  const uint16_t C_CURT = 0xFD96;

  spr.fillRect(x, y, w, h, C_SKY);

  if (isNight) {
    spr.drawPixel(x +  7, y +  5, TFT_WHITE);
    spr.drawPixel(x + 11, y + 20, 0xC618);
    spr.drawPixel(x + 23, y + 17, TFT_WHITE);
    spr.fillCircle(x + 26, y +  8, 3, 0xFFE0);
    spr.fillCircle(x + 28, y +  6, 2, C_SKY);
  }

  spr.drawFastVLine(x + w / 2, y + 2, h - 4, C_SASH);
  spr.drawFastHLine(x + 2, y + h / 2, w - 4, C_SASH);
  spr.drawRect(x,     y,     w,     h,     C_SASH);
  spr.drawRect(x + 1, y + 1, w - 2, h - 2, C_SASH);
  spr.fillRect(x,         y, 4, h, C_CURT);
  spr.fillRect(x + w - 4, y, 4, h, C_CURT);
}

// ======== 時計 (category 4) ========
void drawClockVariant(int16_t x, int16_t y, uint8_t variant) {
  const uint16_t C_BODY = 0x2104;

  if (variant == 0 || variant == 1 || variant == 3) {
    // デジタル（緑文字／赤文字／モノクロ＝白地黒文字）
    bool     mono   = (variant == 3);
    uint16_t bodyC  = mono ? (uint16_t)0xC618 : C_BODY;
    uint16_t C_FACE = mono ? (uint16_t)TFT_WHITE : (uint16_t)0x0000;
    uint16_t C_DIG  = mono ? (uint16_t)0x0000 : (variant == 0) ? (uint16_t)0x07E0 : (uint16_t)0xF800;
    spr.fillRoundRect(x, y, 32, 11, 1, bodyC);
    spr.drawRoundRect(x, y, 32, 11, 1, TFT_BLACK);
    spr.fillRect(x + 1, y + 1, 30, 9, C_FACE);
    spr.setFont(&fonts::Font0);
    spr.setTextColor(C_DIG, C_FACE);
    char hb[3], mb[3];
    snprintf(hb, sizeof(hb), "%02d", (int)currentHour);
    snprintf(mb, sizeof(mb), "%02d", (int)currentMin);
    int16_t hw = (int16_t)spr.textWidth("00");
    spr.drawString(hb, x + 2, y + 1);
    if ((animF & 2) == 0) {
      spr.drawPixel(x + 2 + hw + 1, y + 3, C_DIG);
      spr.drawPixel(x + 2 + hw + 1, y + 6, C_DIG);
    }
    spr.drawString(mb, x + 2 + hw + 4, y + 1);
  } else {
    // アナログ時計（黒／白／ピンク／青）
    uint16_t C_FACE = (variant == 4) ? (uint16_t)TFT_WHITE
                     : (variant == 5) ? (uint16_t)0xFB9A
                     : (variant == 6) ? (uint16_t)0x047F
                     : (uint16_t)0x0000;
    bool     lightFace = (variant == 4 || variant == 5);
    uint16_t C_HOUR = lightFace ? (uint16_t)0x0000 : (uint16_t)0x07E0;
    uint16_t C_MIN  = lightFace ? (uint16_t)0x4208 : (uint16_t)TFT_WHITE;
    const int16_t R  = 7;
    const int16_t cx = x + 16, cy = y + 6;
    spr.fillCircle(cx, cy, R, C_FACE);
    spr.drawCircle(cx, cy, R, TFT_BLACK);
    spr.drawCircle(cx, cy, R - 1, C_BODY);
    // 時針
    float ha = ((currentHour % 12) + currentMin / 60.0f) * 3.14159f / 6.0f - 3.14159f / 2.0f;
    spr.drawLine(cx, cy, cx + (int16_t)((R - 3) * cosf(ha)), cy + (int16_t)((R - 3) * sinf(ha)), C_HOUR);
    // 分針
    float ma = currentMin * 3.14159f / 30.0f - 3.14159f / 2.0f;
    spr.drawLine(cx, cy, cx + (int16_t)((R - 2) * cosf(ma)), cy + (int16_t)((R - 2) * sinf(ma)), C_MIN);
    spr.fillCircle(cx, cy, 1, C_MIN);
  }
}

// ======== その他家具 (category 5) ========
void drawFurnitureVariant(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t variant) {
  if (variant == 0) {
    drawBookshelf(x, y, w, h);
    return;
  }
  if (variant == 1) {
    // テレビ
    const uint16_t C_BODY = 0x39C7;
    const uint16_t C_SCRN = 0x0000;
    const uint16_t C_LEG  = 0x2104;
    int16_t tvH = (int16_t)(h * 2 / 3);
    spr.fillRect(x, y, w, tvH, C_BODY);
    spr.drawRect(x, y, w, tvH, TFT_BLACK);
    spr.fillRect(x + 2, y + 2, w - 4, tvH - 4, C_SCRN);
    // 画面カラーバー
    int16_t barW = (w - 6) / 4;
    const uint16_t bars[4] = { 0xF800, 0x07E0, 0x001F, 0xFFE0 };
    for (int i = 0; i < 4; i++)
      spr.fillRect(x + 3 + i * barW, y + 3, barW, tvH - 6, bars[i]);
    spr.fillCircle(x + w - 4, y + tvH - 3, 1, 0x07E0);  // 電源LED
    // スタンド
    int16_t stW = w / 3, stH = h - tvH;
    int16_t stX = x + w / 2 - stW / 2;
    spr.fillRect(stX, y + tvH, stW, stH - 3, C_LEG);
    spr.drawRect(stX, y + tvH, stW, stH - 3, TFT_BLACK);
    spr.fillRect(x + w / 4, y + h - 3, w / 2, 3, C_LEG);
    spr.drawRect(x + w / 4, y + h - 3, w / 2, 3, TFT_BLACK);
    return;
  }
  if (variant == 2) {
    // 冷蔵庫
    const uint16_t C_BODY = 0xEF5D;
    const uint16_t C_DARK = 0x8C51;
    const uint16_t C_HNDL = 0xC618;
    spr.fillRect(x, y, w, h, C_BODY);
    spr.drawRect(x, y, w, h, TFT_BLACK);
    int16_t divY = y + h / 3;
    spr.drawFastHLine(x, divY,     w, TFT_BLACK);
    spr.drawFastHLine(x, divY + 1, w, C_DARK);
    spr.fillRect(x + w - 5, y + 4,        3, h / 3 - 7,    C_HNDL);
    spr.drawRect(x + w - 5, y + 4,        3, h / 3 - 7,    TFT_BLACK);
    spr.fillRect(x + w - 5, divY + 4,     3, h * 2 / 3 - 9, C_HNDL);
    spr.drawRect(x + w - 5, divY + 4,     3, h * 2 / 3 - 9, TFT_BLACK);
    int16_t fx = x + w / 2, fy = y + 5;
    spr.drawFastHLine(fx - 3, fy + 2, 7, C_DARK);
    spr.drawFastVLine(fx,     fy,     5, C_DARK);
    return;
  }
  if (variant == 3) {
    // 扇風機
    int16_t px = x + w / 2;
    spr.fillRect(px - 2, y + h - 14, 4, 14, 0xC618);
    spr.fillRect(px - 8, y + h - 4, 16, 3, 0x4208);
    spr.fillCircle(px, y + h - 22, 11, 0xDEFB);
    spr.drawCircle(px, y + h - 22, 11, 0x4208);
    spr.drawLine(px, y + h - 22, px - 8, y + h - 28, 0xC618);
    spr.drawLine(px, y + h - 22, px + 8, y + h - 28, 0xC618);
    spr.drawLine(px, y + h - 22, px, y + h - 11, 0xC618);
    spr.fillCircle(px, y + h - 22, 2, 0x4208);
    return;
  }
  if (variant == 4) {
    // たる（下2段＋上1段、○3つ積み）
    const uint16_t C_BAR = 0xC508, C_RING = 0x7A03;
    int16_t bw = w / 2 - 2, bh = h / 2;
    int16_t by = y + h - bh;
    spr.fillRoundRect(x, by, bw, bh, 3, C_BAR);
    spr.drawRoundRect(x, by, bw, bh, 3, C_RING);
    spr.fillRoundRect(x + w / 2, by, bw, bh, 3, C_BAR);
    spr.drawRoundRect(x + w / 2, by, bw, bh, 3, C_RING);
    spr.fillRoundRect(x + w / 4, by - bh + 2, bw, bh, 3, C_BAR);
    spr.drawRoundRect(x + w / 4, by - bh + 2, bw, bh, 3, C_RING);
    return;
  }
  // アクアリウム
  const uint16_t C_WATER = 0x2D7F, C_GLASS = 0xC618;
  spr.fillRect(x, y, w, h, C_WATER);
  spr.drawRect(x, y, w, h, C_GLASS);
  spr.fillRect(x, y - 3, w, 4, C_GLASS);
  spr.fillTriangle(x + 6, y + h / 2, x + 11, y + h / 2 - 3, x + 11, y + h / 2 + 3, 0xFFE0);
  spr.fillTriangle(x + w - 8, y + h / 2 + 6, x + w - 13, y + h / 2 + 3, x + w - 13, y + h / 2 + 9, 0xFD20);
  spr.drawFastHLine(x + 2, y + h - 4, w - 4, 0xBDC0);
}

// ======== かべかけ (category 6) ========
void drawWallHanging(uint8_t variant) {
  if (variant == 0) return;

  const int16_t WX = 184, WY = 36, WW = 30, WH = 28;

  if (variant == 1) {
    // ポスター
    spr.fillRect(WX, WY, WW, WH, 0xA514);
    spr.drawRect(WX, WY, WW, WH, TFT_BLACK);
    spr.fillRect(WX + 3, WY + 3, WW - 6, WH - 6, 0x867D);
    spr.fillEllipse(WX + 10, WY + WH - 6, 9, 6, 0x0560);
    spr.fillEllipse(WX + 22, WY + WH - 7, 8, 5, 0x0400);
    spr.fillCircle(WX + WW - 8, WY + 7, 4, 0xFFE0);
    spr.drawFastHLine(WX + 3, WY + WH - 10, WW - 6, 0x0560);
  } else if (variant == 2) {
    // カレンダー
    spr.fillRect(WX, WY, WW, WH, TFT_WHITE);
    spr.drawRect(WX, WY, WW, WH, TFT_BLACK);
    spr.fillRect(WX, WY, WW, 7, 0xF800);
    spr.setFont(&fonts::Font0);
    spr.setTextColor(TFT_WHITE, 0xF800);
    spr.drawString("JUN", WX + 4, WY + 1);
    for (int gx = 1; gx < 7; gx++)
      spr.drawFastVLine(WX + 2 + gx * 4, WY + 8, WH - 9, 0xC618);
    for (int gy = 0; gy < 4; gy++)
      spr.drawFastHLine(WX + 1, WY + 10 + gy * 5, WW - 2, 0xC618);
  } else if (variant == 3) {
    // かべかけテレビ
    spr.fillRect(WX + WW / 2 - 3, WY, 6, 5, 0x2104);
    spr.drawRect(WX + WW / 2 - 3, WY, 6, 5, TFT_BLACK);
    int16_t TVY = WY + 4, TVH = WH - 4;
    spr.fillRect(WX, TVY, WW, TVH, 0x39C7);
    spr.drawRect(WX, TVY, WW, TVH, TFT_BLACK);
    spr.fillRect(WX + 2, TVY + 2, WW - 4, TVH - 4, 0x0000);
    int16_t bw = (WW - 6) / 4;
    const uint16_t bars[4] = { 0xF800, 0x07E0, 0x001F, 0xFFE0 };
    for (int i = 0; i < 4; i++)
      spr.fillRect(WX + 3 + i * bw, TVY + 3, bw, TVH - 6, bars[i]);
    spr.fillCircle(WX + WW - 4, TVY + TVH - 3, 1, 0x07E0);
  } else if (variant == 4) {
    // テラリウム（壁掛け棚＋ガラス容器＋植物）
    spr.fillRect(WX - 2, WY + WH - 6, WW + 4, 4, 0x9C51);
    spr.fillEllipse(WX + WW / 2, WY + WH - 14, 9, 10, 0xDEFB);
    spr.drawEllipse(WX + WW / 2, WY + WH - 14, 9, 10, 0xC618);
    spr.fillTriangle(WX + WW / 2, WY + WH - 18, WX + WW / 2 - 5, WY + WH - 8, WX + WW / 2 + 1, WY + WH - 8, 0x0560);
    spr.fillTriangle(WX + WW / 2 + 3, WY + WH - 20, WX + WW / 2 - 1, WY + WH - 9, WX + WW / 2 + 6, WY + WH - 9, 0x07E0);
  } else if (variant == 5) {
    // かばん（フック＋ハンドバッグ）
    spr.fillCircle(WX + WW / 2, WY + 3, 2, 0x4208);
    spr.drawEllipse(WX + WW / 2, WY + 10, 7, 6, 0x4208);  // 持ち手の輪っか
    spr.fillRoundRect(WX + WW / 2 - 9, WY + 10, 18, 16, 3, 0xA000);
    spr.drawRoundRect(WX + WW / 2 - 9, WY + 10, 18, 16, 3, 0x7A03);
    spr.fillRect(WX + WW / 2 - 3, WY + 16, 6, 3, 0xFFE0);
  } else {
    // セカンドまど（2個目の窓：かべかけ枠内に小さい窓）
    spr.fillRect(WX, WY, WW, WH, 0x867D);
    spr.drawRect(WX, WY, WW, WH, TFT_WHITE);
    spr.drawFastVLine(WX + WW / 2, WY + 2, WH - 4, TFT_WHITE);
    spr.drawFastHLine(WX + 2, WY + WH / 2, WW - 4, TFT_WHITE);
    spr.fillRect(WX, WY, 3, WH, 0xFD96);
    spr.fillRect(WX + WW - 3, WY, 3, WH, 0xFD96);
  }
}

// ======== 床 (category 7) ========
// 床の台形領域: 上辺(BW_L,BW_B)-(BW_R,BW_B)、下辺(0,H-1)-(W-1,H-1)
void drawFloorVariant(uint8_t variant) {
  if (variant == 0) return;  // デフォルト：白いまま（部屋のベース塗りそのまま）

  uint16_t C_FLOOR, C_LINE;
  switch (variant) {
    case 1:  C_FLOOR = 0xC508; C_LINE = 0x9C51; break;  // ウッドフロア
    case 2:  C_FLOOR = 0xAEDC; C_LINE = 0x7BBF; break;  // ブルータイル
    case 3:  C_FLOOR = 0x2945; C_LINE = 0x07FF; break;  // きんみらい（ネオングリッド）
    case 4:  C_FLOOR = 0xCE99; C_LINE = 0xA534; break;  // ホワイトウッド
    default: C_FLOOR = 0x9492; C_LINE = 0x7BEF; break;  // 打ちっぱなし
  }
  spr.fillTriangle(0, H - 1, W - 1, H - 1, BW_R, BW_B, C_FLOOR);
  spr.fillTriangle(0, H - 1, BW_R,  BW_B,  BW_L, BW_B, C_FLOOR);

  if (variant == 5) return;  // 打ちっぱなしは無地のまま（コンクリート風）

  // 奥行きに合わせて台形内に収まる横線（ウッド系=板目、タイル/きんみらい=境界線）
  for (int16_t y = BW_B + 8; y < H - 1; y += 9) {
    float    t  = (float)(y - BW_B) / (float)(H - 1 - BW_B);
    int16_t  xL = BW_L + (int16_t)((0     - BW_L) * t);
    int16_t  xR = BW_R + (int16_t)((W - 1 - BW_R) * t);
    spr.drawFastHLine(xL, y, xR - xL, C_LINE);
  }
}

// ======== かべがみ (category 8) ========
// 奥の壁の矩形領域: (BW_L,BW_T)-(BW_R,BW_B)、左右の壁（台形）も同じ色で塗る
void drawWallpaperVariant(uint8_t variant, int16_t topY) {
  if (variant == 0) return;  // デフォルト：白いまま

  uint16_t wallColor;
  switch (variant) {
    case 1:  wallColor = 0xAEDF; break;  // ストライプ（水色）
    case 2:  wallColor = 0xFD18; break;  // パステルピンク
    case 3:  wallColor = 0xFFFF; break;  // ドット（地色は白）
    case 4:  wallColor = 0xEEB7; break;  // ベージュ
    default: wallColor = 0x9492; break;  // 打ちっぱなし（コンクリート）
  }

  // 左右の壁（台形領域: 画面端〜奥の壁の端）
  spr.fillTriangle(0, topY, BW_L, BW_T, BW_L, BW_B, wallColor);
  spr.fillTriangle(0, topY, BW_L, BW_B, 0, H - 1, wallColor);
  spr.fillTriangle(W - 1, topY, BW_R, BW_T, BW_R, BW_B, wallColor);
  spr.fillTriangle(W - 1, topY, BW_R, BW_B, W - 1, H - 1, wallColor);

  if (variant == 1) {
    // 奥の壁はストライプ（白×水色）
    for (int16_t x = BW_L; x < BW_R; x += 8)
      spr.fillRect(x, BW_T, 4, BW_B - BW_T, wallColor);
  } else if (variant == 3) {
    // 奥の壁は水玉
    spr.fillRect(BW_L, BW_T, BW_R - BW_L, BW_B - BW_T, wallColor);
    for (int16_t y = BW_T + 4; y < BW_B; y += 8)
      for (int16_t x = BW_L + 4; x < BW_R; x += 10)
        spr.fillCircle(x, y, 2, 0x867D);
  } else {
    // パステルピンク／ベージュ／打ちっぱなし：奥の壁も同色で塗る
    spr.fillRect(BW_L, BW_T, BW_R - BW_L, BW_B - BW_T, wallColor);
  }
}

// ======== かぐモード　家具ハイライト（全カテゴリ表示）========
void drawFurnHighlights(int8_t cat, int16_t topY) {
  const uint16_t C_DIM    = 0x8400;  // 暗いオレンジ（未選択）
  const uint16_t C_BRIGHT = 0xFFE0;  // 明るい黄色（選択中）

  for (int i = 0; i < NUM_FURN_CAT; i++) {
    bool     active = (i == cat);
    uint16_t C = active ? C_BRIGHT : C_DIM;
    switch (i) {
      case 0: // ライト（天井エリア）
        spr.drawRect(104, topY, 32, BW_T - topY + 2, C);
        if (active) spr.drawRect(103, topY - 1, 34, BW_T - topY + 4, C);
        break;
      case 1: // ドア
        spr.drawRect(4,  46, 31, 85, C);
        if (active) spr.drawRect(3,  45, 33, 87, C);
        break;
      case 2: // ラグ
        spr.drawRect(52,  98, 116, 28, C);
        if (active) spr.drawRect(51,  97, 118, 30, C);
        break;
      case 3: // サッシ（窓）
        spr.drawRect(87,  23, 40, 35, C);
        if (active) spr.drawRect(86,  22, 42, 37, C);
        break;
      case 4: // 時計
        spr.drawRect(133, 20, 38, 17, C);
        if (active) spr.drawRect(132, 19, 40, 19, C);
        break;
      case 5: // その他家具
        spr.drawRect(131, 34, 42, 53, C);
        if (active) spr.drawRect(130, 33, 44, 55, C);
        break;
      case 6: // かべかけ（右壁）
        spr.drawRect(181, 33, 36, 34, C);
        if (active) spr.drawRect(180, 32, 38, 36, C);
        break;
      case 7: // 床
        spr.drawRect(2, BW_B + 3, W - 4, H - BW_B - 5, C);
        if (active) spr.drawRect(1, BW_B + 2, W - 2, H - BW_B - 3, C);
        break;
      case 8: // かべがみ（奥の壁）
        spr.drawRect(BW_L, BW_T, BW_R - BW_L, BW_B - BW_T, C);
        if (active) spr.drawRect(BW_L - 1, BW_T - 1, BW_R - BW_L + 2, BW_B - BW_T + 2, C);
        break;
    }
  }

  // 選択中カテゴリ名を右下に表示
  spr.setFont(&fonts::efontJA_12);
  int16_t lw = (int16_t)spr.textWidth(FURN_CAT_NAMES[cat]);
  spr.fillRect(W - lw - 6, H - 14, lw + 4, 14, TFT_BLACK);
  spr.setTextColor(0xFFE0, TFT_BLACK);
  spr.drawString(FURN_CAT_NAMES[cat], W - lw - 4, H - 13);
}

// ======== かぐ選択画面 (MODE_FURN) ========
void drawFurnScreen() {
  const uint16_t BG = 0x000F;
  spr.fillRect(0, 0, W, H, BG);  // フル画面（メニューバーなし）

  // タイトル行
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xFFE0, BG);
  spr.drawString(FURN_CAT_NAMES[furnCursor], 6, 2);
  spr.setTextColor(0x528A, BG);
  spr.drawString("Aでそうび/こうにゅう", 80, 2);

  const int16_t LIST_Y = 16;
  const int8_t  NVAR   = (int8_t)FURN_NUM_VARS[furnCursor];
  const int16_t ROW_H  = (H - LIST_Y - 2) / NVAR;

  for (int v = 0; v < NVAR; v++) {
    int16_t iy  = LIST_Y + v * ROW_H;
    bool    sel = (v == furnListCur);
    uint16_t rbg = sel ? (uint16_t)0x2945 : BG;
    if (sel) spr.fillRect(0, iy, W - 3, ROW_H, rbg);

    int16_t ty  = iy + (ROW_H - 12) / 2;
    bool equipped = (equippedFurn[furnCursor] == (int8_t)v);
    bool owned    = (v == 0) || ownedFurn[furnOwnedIdx(furnCursor, v)];

    // 装備マーク（Font0 の "*"）
    spr.setFont(&fonts::Font0);
    if (equipped) {
      spr.setTextColor(0xFFE0, rbg);
      spr.drawString("*", 6, ty + 2);
    }

    // バリアント名
    spr.setFont(&fonts::efontJA_12);
    uint16_t nameFg = equipped ? (uint16_t)0xFFE0
                    : (owned   ? (sel ? (uint16_t)TFT_WHITE : (uint16_t)0xC618)
                               : (uint16_t)0x4208);
    spr.setTextColor(nameFg, rbg);
    spr.drawString(FURN_VAR_NAMES[furnCursor][v], 18, ty);

    // 右側：価格/状態
    if (v == 0) {
      spr.setTextColor(equipped ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString(equipped ? "そうび中" : "デフォルト", W - 70, ty);
    } else if (owned) {
      spr.setTextColor(equipped ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString(equipped ? "そうび中" : "もちもの", W - 62, ty);
    } else {
      char pbuf[10];
      snprintf(pbuf, sizeof(pbuf), "¥%ld", (long)FURN_SHOP_PRICES[furnOwnedIdx(furnCursor, v)]);
      spr.setTextColor(sel ? (uint16_t)0xFFE0 : (uint16_t)0x528A, rbg);
      spr.drawString(pbuf, W - 46, ty);
    }
  }

  // スクロールバー不要（3行固定）
}

// -----------------------------------------------------------------------
// ずかん：かぐプレビュー（簡易ミニルーム or 柄スワッチ）
// px,py,pw,ph = プレビュー領域（パネル全体）
// -----------------------------------------------------------------------
void drawZukanFurnPreview(int16_t px, int16_t py, int16_t pw, int16_t ph, int8_t cat, int8_t variant) {
  // 床・かべがみは「柄の正方形」のみでOK（部屋の文脈は省略）
  if (cat == 7) {
    uint16_t c;
    switch (variant) {
      case 1:  c = 0xC508; break;  // ウッドフロア
      case 2:  c = 0xAEDC; break;  // ブルータイル
      case 3:  c = 0x2945; break;  // きんみらい
      case 4:  c = 0xCE99; break;  // ホワイトウッド
      case 5:  c = 0x9492; break;  // 打ちっぱなし
      default: c = TFT_WHITE; break;
    }
    int16_t  s = (int16_t)min(pw, ph) - 16;
    int16_t  sx = px + (pw - s) / 2, sy = py + (ph - s) / 2;
    spr.fillRect(sx, sy, s, s, c);
    spr.drawRect(sx, sy, s, s, TFT_BLACK);
    return;
  }
  if (cat == 8) {
    uint16_t c;
    switch (variant) {
      case 1:  c = 0xAEDF; break;  // ストライプ
      case 2:  c = 0xFD18; break;  // パステルピンク
      case 3:  c = TFT_WHITE; break;  // ドット（地色）
      case 4:  c = 0xEEB7; break;  // ベージュ
      case 5:  c = 0x9492; break;  // 打ちっぱなし
      default: c = TFT_WHITE; break;
    }
    int16_t  s = (int16_t)min(pw, ph) - 16;
    int16_t  sx = px + (pw - s) / 2, sy = py + (ph - s) / 2;
    spr.fillRect(sx, sy, s, s, c);
    if (variant == 1) {
      for (int16_t x = sx; x < sx + s; x += 8) spr.fillRect(x, sy, 4, s, TFT_WHITE);
    } else if (variant == 3) {
      for (int16_t y = sy + 4; y < sy + s; y += 8)
        for (int16_t x = sx + 4; x < sx + s; x += 8) spr.fillCircle(x, y, 2, 0x867D);
    }
    spr.drawRect(sx, sy, s, s, TFT_BLACK);
    return;
  }

  // それ以外：簡易ミニルーム（壁+床）の中にアイテムを置いた見た目
  int16_t wallH = (int16_t)(ph * 3 / 5);
  spr.fillRect(px, py,         pw, wallH,      0xDEFB);  // 壁（淡い白）
  spr.fillRect(px, py + wallH, pw, ph - wallH, 0xE71C);  // 床（淡い茶）
  spr.drawFastHLine(px, py + wallH, pw, 0x9492);
  spr.drawRect(px, py, pw, ph, 0x4208);

  int16_t cx = (int16_t)(px + pw / 2);
  int16_t floorLine = (int16_t)(py + wallH);

  switch (cat) {
    case 0: {  // ライト
      int16_t lx = cx, ly = py + 10;
      const uint16_t c1 = 0xFFE0, c2 = 0xFEA0;
      if (variant == 0) {
        spr.drawFastVLine(lx, py, 8, 0x8410);
        spr.fillEllipse(lx, ly, 9, 3, c1);
        spr.drawEllipse(lx, ly, 9, 3, TFT_BLACK);
      } else if (variant == 1) {
        spr.drawFastVLine(lx, py, 6, 0x8410);
        spr.fillTriangle(lx - 8, ly + 4, lx + 8, ly + 4, lx, ly - 2, c1);
        spr.drawLine(lx - 8, ly + 4, lx, ly - 2, TFT_BLACK);
        spr.drawLine(lx + 8, ly + 4, lx, ly - 2, TFT_BLACK);
      } else if (variant == 2) {
        spr.drawFastVLine(lx, py, 6, 0x8410);
        spr.fillEllipse(lx, ly, 9, 2, c1);
        spr.drawEllipse(lx, ly, 9, 2, TFT_BLACK);
        spr.fillCircle(lx - 9, ly + 3, 1, c2);
        spr.fillCircle(lx + 9, ly + 3, 1, c2);
      } else if (variant == 3) {
        // ちょうちん
        spr.drawFastVLine(lx, py, 6, 0x8410);
        spr.fillRoundRect(lx - 6, ly - 4, 12, 12, 5, 0xF800);
        spr.drawRoundRect(lx - 6, ly - 4, 12, 12, 5, 0x8000);
      } else if (variant == 4) {
        // ダウンライト
        spr.fillCircle(lx, ly, 6, 0xC618);
        spr.drawCircle(lx, ly, 6, 0x4208);
        spr.fillCircle(lx, ly, 3, TFT_WHITE);
      } else {
        // スポットライト
        spr.fillTriangle(lx - 7, ly + 6, lx + 7, ly + 6, lx, ly + 16, c1);
        spr.fillRect(lx - 6, ly - 2, 12, 6, 0x4208);
      }
      break;
    }
    case 1: {  // ドア
      uint16_t C_WOOD, C_DARK;
      doorColors((uint8_t)variant, C_WOOD, C_DARK);
      int16_t dw = 18, dh = 34, dx = cx - dw / 2, dy = floorLine - dh;
      spr.fillRect(dx, dy, dw, dh, C_WOOD);
      spr.drawRect(dx, dy, dw, dh, C_DARK);
      if (variant == 5) spr.drawRect(dx + 3, dy + 4, dw - 6, dh - 8, C_DARK);
      spr.fillCircle(dx + dw - 4, dy + dh / 2, 1, 0xFE60);
      break;
    }
    case 2: {  // ラグ
      if (variant == 3) {
        spr.fillEllipse(cx, py + ph - 10, pw / 2 - 14, 7, 0xFDDF);
        spr.drawEllipse(cx, py + ph - 10, pw / 2 - 14, 7, 0xFB9A);
      } else if (variant == 4 || variant == 5) {
        uint16_t c = (variant == 4) ? (uint16_t)0x8410 : (uint16_t)0xDEFB;
        spr.fillRect(cx - (pw / 2 - 16), py + ph - 16, pw - 32, 14, c);
        spr.drawRect(cx - (pw / 2 - 16), py + ph - 16, pw - 32, 14, 0x4208);
      } else {
        uint16_t C_RUG = (variant == 1) ? (uint16_t)0x001F : (variant == 2) ? (uint16_t)0x0560 : (uint16_t)0xB000;
        spr.fillEllipse(cx, py + ph - 10, pw / 2 - 12, 7, C_RUG);
        spr.drawEllipse(cx, py + ph - 10, pw / 2 - 12, 7, TFT_BLACK);
      }
      break;
    }
    case 3: {  // サッシ（窓）
      uint16_t C_SASH;
      switch (variant) {
        case 1:  C_SASH = 0xC508; break;
        case 2:  C_SASH = 0x2104; break;
        case 3:  C_SASH = 0xC618; break;
        case 4:  C_SASH = 0xFEA0; break;
        case 5:  C_SASH = 0xB000; break;
        default: C_SASH = TFT_WHITE; break;
      }
      int16_t  ww = 28, wh = 22, wx = cx - ww / 2, wy = py + 6;
      spr.fillRect(wx, wy, ww, wh, 0x867D);
      spr.drawFastVLine(wx + ww / 2, wy, wh, C_SASH);
      spr.drawFastHLine(wx, wy + wh / 2, ww, C_SASH);
      spr.drawRect(wx, wy, ww, wh, C_SASH);
      break;
    }
    case 4: {  // 時計
      if (variant == 0 || variant == 1 || variant == 3) {
        bool     mono  = (variant == 3);
        uint16_t bodyC = mono ? (uint16_t)0xC618 : (uint16_t)0x2104;
        uint16_t faceC = mono ? (uint16_t)TFT_WHITE : (uint16_t)TFT_BLACK;
        uint16_t dig   = mono ? (uint16_t)TFT_BLACK : (variant == 0) ? (uint16_t)0x07E0 : (uint16_t)0xF800;
        spr.fillRoundRect(cx - 16, py + 8, 32, 11, 1, bodyC);
        spr.drawRoundRect(cx - 16, py + 8, 32, 11, 1, TFT_BLACK);
        spr.fillRect(cx - 15, py + 9, 30, 9, faceC);
        spr.setFont(&fonts::Font0);
        spr.setTextColor(dig, faceC);
        spr.drawString("12:30", cx - 13, py + 10);
      } else {
        uint16_t faceC = (variant == 4) ? (uint16_t)TFT_WHITE
                        : (variant == 5) ? (uint16_t)0xFB9A
                        : (variant == 6) ? (uint16_t)0x047F
                        : (uint16_t)TFT_BLACK;
        bool     lightFace = (variant == 4 || variant == 5);
        spr.fillCircle(cx, py + 14, 9, faceC);
        spr.drawCircle(cx, py + 14, 9, 0x2104);
        spr.drawLine(cx, py + 14, cx + 4, py + 10, lightFace ? (uint16_t)TFT_BLACK : (uint16_t)0x07E0);
        spr.drawLine(cx, py + 14, cx, py + 8, lightFace ? (uint16_t)0x4208 : (uint16_t)TFT_WHITE);
      }
      break;
    }
    case 5: {  // その他家具
      int16_t fw = 30, fh = 36, fx = cx - fw / 2, fy = floorLine - fh;
      if (variant == 0) {
        drawBookshelf(fx, fy, fw, fh);
      } else if (variant == 1) {
        spr.fillRect(fx, fy, fw, fh * 2 / 3, 0x39C7);
        spr.drawRect(fx, fy, fw, fh * 2 / 3, TFT_BLACK);
        spr.fillRect(fx + 2, fy + 2, fw - 4, fh * 2 / 3 - 4, TFT_BLACK);
      } else if (variant == 2) {
        spr.fillRect(fx, fy, fw, fh, 0xEF5D);
        spr.drawRect(fx, fy, fw, fh, TFT_BLACK);
        spr.drawFastHLine(fx, fy + fh / 3, fw, TFT_BLACK);
      } else if (variant == 3) {
        // 扇風機
        int16_t px2 = fx + fw / 2;
        spr.fillRect(px2 - 1, fy + fh - 12, 3, 12, 0xC618);
        spr.fillCircle(px2, fy + fh - 22, 9, 0xDEFB);
        spr.drawCircle(px2, fy + fh - 22, 9, 0x4208);
        spr.fillCircle(px2, fy + fh - 22, 2, 0x4208);
      } else if (variant == 4) {
        // たる（○3つ積み）
        spr.fillCircle(fx + 6,  fy + fh - 6,  6, 0xC508);
        spr.fillCircle(fx + 20, fy + fh - 6,  6, 0xC508);
        spr.fillCircle(fx + 13, fy + fh - 17, 6, 0xC508);
        spr.drawCircle(fx + 6,  fy + fh - 6,  6, 0x7A03);
        spr.drawCircle(fx + 20, fy + fh - 6,  6, 0x7A03);
        spr.drawCircle(fx + 13, fy + fh - 17, 6, 0x7A03);
      } else {
        // アクアリウム
        spr.fillRect(fx, fy + fh / 3, fw, fh * 2 / 3, 0x2D7F);
        spr.drawRect(fx, fy + fh / 3, fw, fh * 2 / 3, 0xC618);
        spr.fillTriangle(fx + 8, fy + fh - 10, fx + 12, fy + fh - 13, fx + 12, fy + fh - 7, 0xFFE0);
      }
      break;
    }
    case 6: {  // かべかけ（なし=variant0は何も置かない）
      int16_t ww = 24, wh = 20, wx = cx - ww / 2, wy = py + 8;
      if (variant == 1 || variant == 2 || variant == 3) {
        uint16_t bg = (variant == 1) ? (uint16_t)0xA514 : (variant == 2) ? (uint16_t)TFT_WHITE : (uint16_t)0x39C7;
        spr.fillRect(wx, wy, ww, wh, bg);
        spr.drawRect(wx, wy, ww, wh, TFT_BLACK);
      } else if (variant == 4) {
        // テラリウム
        spr.fillEllipse(cx, wy + wh / 2, 7, 8, 0xDEFB);
        spr.drawEllipse(cx, wy + wh / 2, 7, 8, 0xC618);
        spr.fillTriangle(cx, wy + 3, cx - 4, wy + wh - 4, cx + 1, wy + wh - 4, 0x0560);
      } else if (variant == 5) {
        // かばん
        spr.drawEllipse(cx, wy + 4, 5, 4, 0x4208);
        spr.fillRoundRect(cx - 7, wy + 6, 14, 12, 2, 0xA000);
        spr.drawRoundRect(cx - 7, wy + 6, 14, 12, 2, 0x7A03);
      } else if (variant == 6) {
        // セカンドまど
        spr.fillRect(wx, wy, ww, wh, 0x867D);
        spr.drawRect(wx, wy, ww, wh, TFT_WHITE);
        spr.drawFastVLine(wx + ww / 2, wy + 1, wh - 2, TFT_WHITE);
        spr.drawFastHLine(wx + 1, wy + wh / 2, ww - 2, TFT_WHITE);
      }
      break;
    }
  }
}
