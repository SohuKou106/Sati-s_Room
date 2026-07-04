// 部屋・家具・キャラクター・吹き出し描画

// -----------------------------------------------------------------------
// 星空背景（固定星+点滅星）。コインあつめ・おはなシュートで共用。
// フィーバー中は星雲（淡い色のにじみ）を追加し、星の数も増やして豪華にする。
// -----------------------------------------------------------------------
void drawStarrySky(uint32_t fixedSeed, uint32_t blinkSeed, int16_t w, int16_t h) {
  if (feverMode) {
    static const uint16_t NEB_COLORS[3] = { 0x4010, 0x2817, 0x180C };  // 紫・青紫・濃い青
    uint32_t ns = fixedSeed ^ 0x9E3779B9u;
    for (int n = 0; n < 3; n++) {
      ns = ns * 1664525u + 1013904223u;
      int16_t nx = (int16_t)((ns >> 16) % w);
      ns = ns * 1664525u + 1013904223u;
      int16_t ny = (int16_t)((ns >> 16) % h);
      uint16_t nc = NEB_COLORS[n];
      int16_t nr = (int16_t)(12 + n * 5);
      spr.fillCircle(nx, ny, nr, nc);
      spr.fillCircle((int16_t)(nx - nr / 2), (int16_t)(ny + nr / 3), (int16_t)(nr * 2 / 3), nc);
      spr.fillCircle((int16_t)(nx + nr / 2), (int16_t)(ny - nr / 4), (int16_t)(nr * 2 / 3), nc);
    }
  }

  int fixedCount = feverMode ? 70 : 40;
  uint32_t s = fixedSeed;
  for (int i = 0; i < fixedCount; i++) {
    s = s * 1664525u + 1013904223u;
    int16_t sx = (int16_t)((s >> 16) % w);
    s = s * 1664525u + 1013904223u;
    int16_t sy = (int16_t)((s >> 16) % h);
    spr.drawPixel(sx, sy, (i & 3) == 0 ? TFT_WHITE : 0x8410);
  }

  int blinkCount = feverMode ? 20 : 10;
  s = blinkSeed;
  for (int i = 0; i < blinkCount; i++) {
    s = s * 1664525u + 1013904223u;
    int16_t sx = (int16_t)((s >> 16) % w);
    s = s * 1664525u + 1013904223u;
    int16_t sy = (int16_t)((s >> 16) % h);
    if (((animF & 1) ^ (i & 1)) == 0) spr.drawPixel(sx, sy, TFT_WHITE);
  }
}

// -----------------------------------------------------------------------
// トロフィー（8×9px）
// -----------------------------------------------------------------------
void drawTrophy(int16_t x, int16_t y, uint16_t color, bool earned) {
  uint16_t c = earned ? color : (uint16_t)0x4208;
  spr.fillRect(x + 1, y,     6, 5, c);   // カップ本体
  spr.drawPixel(x,     y + 1, c);         // 左ハンドル
  spr.drawPixel(x,     y + 2, c);
  spr.drawPixel(x + 7, y + 1, c);         // 右ハンドル
  spr.drawPixel(x + 7, y + 2, c);
  spr.fillRect(x + 3, y + 5, 2, 2, c);   // 軸
  spr.fillRect(x + 1, y + 7, 6, 2, c);   // 台座
  if (earned) {
    spr.drawRect(x + 1, y,     6, 5, TFT_BLACK);
    spr.drawRect(x + 1, y + 7, 6, 2, TFT_BLACK);
  }
}

// -----------------------------------------------------------------------
// 玄関ドア（左側面の壁に透視投影）— バリアント対応版はday23_furn.ino
// -----------------------------------------------------------------------
void drawDoorLeft() { drawDoorLeftVariant(equippedFurn[1]); }

// -----------------------------------------------------------------------
// ドア選択矢印（ドアの上に黄色の下向き矢印）
// -----------------------------------------------------------------------
void drawDoorArrow() {
  const uint16_t C = 0xFFE0;
  const int16_t  AX = 20;
  spr.fillRect(AX - 2, 22, 4, 14, C);
  spr.drawRect(AX - 2, 22, 4, 14, TFT_BLACK);
  spr.fillTriangle(AX - 6, 36, AX + 6, 36, AX, 46, C);
  spr.drawTriangle(AX - 6, 36, AX + 6, 36, AX, 46, TFT_BLACK);
}

// -----------------------------------------------------------------------
// 窓（時刻によって空の色・演出を変える）
// -----------------------------------------------------------------------
void drawWindow(int16_t x, int16_t y, int16_t w, int16_t h) {
  // 時間帯判定
  bool isDay   = (currentHour >= 6  && currentHour < 17);
  bool isEvening = (currentHour >= 17 && currentHour < 19);
  bool isNight = (!isDay && !isEvening);

  // 6月の雨の日は、屋外シーンと同様に曇り空を映す（デバッグコマンドにも対応）
  bool    overrideActive = (debugSeasonMonth >= 0);
  uint8_t effMonth        = overrideActive ? (uint8_t)debugSeasonMonth : currentMonth;
  bool    isRainyDay      = overrideActive ? (effMonth == 6) : (effMonth == 6 && seasonRainToday);

  uint16_t C_SKY = isRainyDay ? (isNight ? 0x6B6D : 0xA534)
                               : (isDay ? 0x867D : isEvening ? 0xFCA0 : 0x0010);
  const uint16_t C_SASH = TFT_WHITE;
  const uint16_t C_CURT = 0xFD96;

  spr.fillRect(x, y, w, h, C_SKY);

  if (isRainyDay) {
    // 雲（太陽・月は出さない）
    spr.fillEllipse(x +  9, y +  9, 6, 3, 0xDEFB);
    spr.fillEllipse(x + 16, y + 11, 5, 3, 0xB596);
    spr.fillEllipse(x + 13, y + 21, 6, 3, 0xDEFB);
  } else if (isNight) {
    // 星（3点）
    spr.drawPixel(x +  7, y +  5, TFT_WHITE);
    spr.drawPixel(x + 11, y + 20, 0xC618);
    spr.drawPixel(x + 23, y + 17, TFT_WHITE);
    // 三日月（右上ペイン）
    spr.fillCircle(x + 26, y +  8, 3, 0xFFE0);   // 月本体
    spr.fillCircle(x + 28, y +  6, 2, C_SKY);     // くり抜きで三日月に
  }

  spr.drawFastVLine(x + w / 2, y + 2, h - 4, C_SASH);
  spr.drawFastHLine(x + 2, y + h / 2, w - 4, C_SASH);
  spr.drawRect(x,     y,     w,     h,     C_SASH);
  spr.drawRect(x + 1, y + 1, w - 2, h - 2, C_SASH);
  spr.fillRect(x,         y, 4, h, C_CURT);
  spr.fillRect(x + w - 4, y, 4, h, C_CURT);
}

// -----------------------------------------------------------------------
// 本棚
// -----------------------------------------------------------------------
void drawBookshelf(int16_t x, int16_t y, int16_t w, int16_t h) {
  const uint16_t C_WOOD = 0xC508;
  const uint16_t C_DARK = 0x7A03;
  const uint16_t C_BG   = 0xFFDF;

  spr.fillRect(x, y, w, h, C_BG);
  spr.fillRect(x,         y, 2, h, C_WOOD);
  spr.fillRect(x + w - 2, y, 2, h, C_WOOD);
  spr.fillRect(x,         y, w, 2, C_WOOD);

  int16_t s1y = y + h / 3;
  int16_t s2y = y + h * 2 / 3;
  spr.fillRect(x, s1y, w, 2, C_WOOD);
  spr.fillRect(x, s2y, w, 2, C_WOOD);
  spr.drawRect(x, y, w, h, C_DARK);

  int16_t bx = x + 2;
  int16_t bw = (w - 5) / 3;

  int16_t bh1 = s1y - y - 4;
  uint16_t c1[] = { 0xF800, 0x001F, 0xFFE0 };
  for (int i = 0; i < 3; i++)
    spr.fillRect(bx + i * (bw + 1), y + 3, bw, bh1, c1[i]);

  int16_t bh2 = s2y - s1y - 4;
  uint16_t c2[] = { 0x07E0, 0xFC00, 0x601F };
  for (int i = 0; i < 3; i++)
    spr.fillRect(bx + i * (bw + 1), s1y + 3, bw, bh2, c2[i]);

  int16_t bh3 = y + h - s2y - 4;
  uint16_t c3[] = { 0xFB00, 0x0400 };
  for (int i = 0; i < 2; i++)
    spr.fillRect(bx + i * (bw + 1), s2y + 3, bw, bh3, c3[i]);
}

// -----------------------------------------------------------------------
// デジタル時計（本棚の上に置く）
// -----------------------------------------------------------------------
void drawClock(int16_t x, int16_t y) {
  const uint16_t C_BODY = 0x2104;
  const uint16_t C_FACE = 0x0000;
  const uint16_t C_DIG  = 0x07E0;  // 緑の数字

  // 筐体（小さめ）
  spr.fillRoundRect(x, y, 32, 11, 1, C_BODY);
  spr.drawRoundRect(x, y, 32, 11, 1, TFT_BLACK);
  spr.fillRect(x + 1, y + 1, 30, 9, C_FACE);

  spr.setFont(&fonts::Font0);
  spr.setTextColor(C_DIG, C_FACE);

  char hourBuf[3], minBuf[3];
  snprintf(hourBuf, sizeof(hourBuf), "%02d", (int)currentHour);
  snprintf(minBuf, sizeof(minBuf), "%02d", (int)currentMin);

  // 時・分を固定座標で描画（コロン点滅でも分の位置がずれない）
  int16_t hw = (int16_t)spr.textWidth("00");
  spr.drawString(hourBuf, x + 2, y + 1);
  if ((animF & 2) == 0) {                        // コロンをピクセルで点滅
    spr.drawPixel(x + 2 + hw + 1, y + 3, C_DIG);
    spr.drawPixel(x + 2 + hw + 1, y + 6, C_DIG);
  }
  spr.drawString(minBuf, x + 2 + hw + 4, y + 1);
}

// -----------------------------------------------------------------------
// 季節イベント: かがみもち（1/1・元旦、部屋の床に置く）
// -----------------------------------------------------------------------
void drawKagamiMochi(int16_t x, int16_t y) {
  // 台（小さな丸盆）
  spr.fillEllipse(x, y + 6, 12, 4, 0xA514);
  spr.drawEllipse(x, y + 6, 12, 4, TFT_BLACK);
  // 下の餅（大）
  spr.fillEllipse(x, y, 10, 6, TFT_WHITE);
  spr.drawEllipse(x, y, 10, 6, 0xC618);
  // 上の餅（小）
  spr.fillEllipse(x, y - 7, 7, 5, TFT_WHITE);
  spr.drawEllipse(x, y - 7, 7, 5, 0xC618);
  // 橙（だいだい）
  spr.fillCircle(x, y - 13, 4, 0xFC60);
  spr.drawCircle(x, y - 13, 4, TFT_BLACK);
  // 葉（橙の下、緑）
  spr.fillTriangle(x - 4, y - 11, x, y - 11, x - 2, y - 16, 0x07E0);
}

// -----------------------------------------------------------------------
// 季節イベント: 桃とおひなさまセット（3/3・桃の節句、部屋の床に置く）
// -----------------------------------------------------------------------
void drawHinaSet(int16_t x, int16_t y) {
  // 桃の枝（左、ピンクの花）
  spr.drawLine(x - 18, y + 4, x - 9, y - 11, 0x6360);
  spr.fillCircle(x - 16, y - 1, 2, 0xFB9A);
  spr.fillCircle(x - 13, y - 6, 2, 0xFD18);
  spr.fillCircle(x - 9,  y - 11, 2, 0xFB9A);
  spr.fillCircle(x - 12, y - 11, 2, 0xFD18);

  // 緋毛せん（赤い敷物・台座）
  spr.fillRect(x - 1, y + 2, 24, 6, 0xF800);
  spr.drawRect(x - 1, y + 2, 24, 6, TFT_BLACK);

  // お内裏様（男雛、黒い着物＋烏帽子）
  spr.fillTriangle(x + 2, y + 2, x + 10, y + 2, x + 6, y - 7, TFT_BLACK);
  spr.fillCircle(x + 6, y - 9, 3, 0xFDE0);
  spr.fillRect(x + 4, y - 13, 4, 3, TFT_BLACK);

  // お雛様（女雛、赤い着物＋冠）
  spr.fillTriangle(x + 12, y + 2, x + 20, y + 2, x + 16, y - 7, 0xF800);
  spr.fillCircle(x + 16, y - 9, 3, 0xFDE0);
  spr.fillRect(x + 14, y - 12, 4, 2, 0xFFE0);
}

// -----------------------------------------------------------------------
// 部屋（ホーム）
// -----------------------------------------------------------------------
void drawRoom() {
  int16_t topY = (menuVisible && appMode != MODE_FURN_CAT) ? MENU_H : 0;
  spr.fillRect(0, topY, W, H - topY, TFT_WHITE);

  // かべがみ（奥の壁）・床（バリアント対応、それぞれの面の上に乗る家具より先に描く）
  drawWallpaperVariant(equippedFurn[8], topY);
  drawFloorVariant(equippedFurn[7]);

  drawDoorLeft();
  drawWindowVariant(89, 25, 36, 31, equippedFurn[3]);

  // シーリングライト（バリアント対応）
  drawCeilingLightVariant(topY, equippedFurn[0]);

  drawClockVariant(136, 23, equippedFurn[4]);
  drawFurnitureVariant(134, 37, 36, 47, equippedFurn[5]);

  // ラグ（バリアント対応）
  drawRugVariant(equippedFurn[2]);

  // かべかけ（右壁）
  drawWallHanging(equippedFurn[6]);

  // 季節イベント: かがみもち（1/1）/ 桃とおひなさまセット（3/3）。同じ空き床スペースを共用（日付が重ならないため）
  if (isNewYearsDayNow())   drawKagamiMochi(195, 118);
  if (isHinaMatsuriDayNow()) drawHinaSet(178, 118);

  spr.drawRect(BW_L, BW_T, BW_R - BW_L, BW_B - BW_T, TFT_BLACK);
  spr.drawLine(BW_L, BW_B, 0,     H - 1, TFT_BLACK);
  spr.drawLine(BW_R, BW_B, W - 1, H - 1, TFT_BLACK);
  spr.drawLine(BW_L, BW_T, 0,     topY,  TFT_BLACK);
  spr.drawLine(BW_R, BW_T, W - 1, topY,  TFT_BLACK);
}

// -----------------------------------------------------------------------
// 季節イベント: 花火（8月の夜、屋外で自動発射）
// -----------------------------------------------------------------------
void updateAndDrawFireworks(uint32_t now) {
  static const uint16_t FW_COLORS[5] = { 0xF800, 0xFFE0, 0x07FF, 0xF81F, 0x07E0 };
  const uint32_t DUR = 700;

  // 新しい花火の発射（空いているスロットがあれば、短い間隔でどんどん打ち上げる）
  if (fwNextMs == 0) fwNextMs = now + (uint32_t)random(80, 300);
  if (now >= fwNextMs) {
    for (int i = 0; i < FW_MAX; i++) {
      if (fwStartMs[i] == 0) {
        fwStartMs[i] = now;
        fwX[i] = (int16_t)random(40, 220);
        fwY[i] = (int16_t)random(14, 45);
        fwColor[i] = FW_COLORS[random(5)];
        break;
      }
    }
    fwNextMs = now + (uint32_t)random(80, 300);
  }

  // 発火中の全スロットを描画
  for (int i = 0; i < FW_MAX; i++) {
    if (fwStartMs[i] == 0) continue;
    uint32_t elapsed = now - fwStartMs[i];
    if (elapsed >= DUR) {
      fwStartMs[i] = 0;
      continue;
    }
    float   t      = (float)elapsed / DUR;
    int16_t radius = (int16_t)(t * 18.0f);
    if (t < 0.5f) spr.fillCircle(fwX[i], fwY[i], 1, TFT_WHITE);   // 中心の光
    if (t < 0.8f) {
      for (int k = 0; k < 8; k++) {
        float ang = k * (2.0f * 3.14159265f / 8.0f);
        int16_t px = (int16_t)(fwX[i] + cosf(ang) * radius);
        int16_t py = (int16_t)(fwY[i] + sinf(ang) * radius);
        spr.drawPixel(px, py, fwColor[i]);
      }
    }
  }
}

// -----------------------------------------------------------------------
// 季節イベント: サンタの影（12/24の夜、空を横切る）
// -----------------------------------------------------------------------
void updateAndDrawSanta(uint32_t now) {
  if (santaNextMs == 0) santaNextMs = now + (uint32_t)random(3000, 8000);

  if (santaStartMs == 0) {
    if (now >= santaNextMs) santaStartMs = now;
    return;
  }

  const uint32_t DUR = 4000;
  uint32_t elapsed = now - santaStartMs;
  if (elapsed >= DUR) {
    santaStartMs = 0;
    santaNextMs  = now + (uint32_t)random(8000, 20000);
    return;
  }

  float   t  = (float)elapsed / DUR;
  int16_t sx = (int16_t)(-30 + t * (W + 60));
  int16_t sy = 22;
  const uint16_t C = TFT_BLACK;

  spr.fillEllipse(sx, sy, 10, 3, C);            // そりの影
  spr.fillRect(sx - 11, sy - 2, 3, 4, C);        // そり後部
  spr.fillCircle(sx - 4, sy - 4, 2, C);          // サンタ（座った影）

  for (int i = 0; i < 4; i++) {                  // トナカイ4頭の簡易シルエット
    int16_t rx = (int16_t)(sx + 14 + i * 9);
    spr.fillEllipse(rx, sy - 1, 4, 2, C);
    spr.drawLine(rx + 3, sy - 1, rx + 6, sy - 4, C);  // 角
    spr.drawFastVLine(rx - 2, sy + 1, 2, C);           // 足
    spr.drawFastVLine(rx + 2, sy + 1, 2, C);
  }
}

// -----------------------------------------------------------------------
// 季節イベント: 雪（12/24の夜、画面全体に降らせる）
// -----------------------------------------------------------------------
void drawSnowfall(uint32_t now) {
  const int N = 20;
  uint32_t s = 12345u;
  for (int i = 0; i < N; i++) {
    s = s * 1664525u + 1013904223u;
    int16_t sx    = (int16_t)((s >> 16) % W);
    s = s * 1664525u + 1013904223u;
    uint32_t phase = (s >> 16) % H;
    int16_t sy    = (int16_t)((phase + now / 40 + (uint32_t)i * 5) % H);
    spr.drawPixel(sx, sy, TFT_WHITE);
    spr.drawPixel(sx, (int16_t)((sy + 1) % H), TFT_WHITE);
  }
}

// -----------------------------------------------------------------------
// 季節イベント: 桜（4月のランダムな日の昼、屋外に降らせる）
// -----------------------------------------------------------------------
void drawSakuraPetals(uint32_t now, int16_t groundY) {
  const uint16_t C_SAKURA = 0xFD96;  // ピンク（窓カーテンと同色を再利用）

  // 降る花びら（雪より遅くゆっくり落ちる）
  const int N = 14;
  uint32_t s = 54321u;
  for (int i = 0; i < N; i++) {
    s = s * 1664525u + 1013904223u;
    int16_t sx    = (int16_t)((s >> 16) % W);
    s = s * 1664525u + 1013904223u;
    uint32_t phase = (s >> 16) % H;
    int16_t sy    = (int16_t)((phase + now / 80 + (uint32_t)i * 7) % H);
    spr.fillRect(sx, sy, 2, 2, C_SAKURA);
  }

  // 地面に積もった花びら（まばらな固定配置）
  const int GP = 8;
  uint32_t g = 98765u;
  for (int i = 0; i < GP; i++) {
    g = g * 1664525u + 1013904223u;
    int16_t gx = (int16_t)((g >> 16) % (W - 20)) + 10;
    g = g * 1664525u + 1013904223u;
    int16_t gy = (int16_t)((g >> 16) % (H - groundY - 6)) + groundY + 3;
    spr.fillCircle(gx, gy, 1, C_SAKURA);
  }
}

// -----------------------------------------------------------------------
// 季節イベント: こいのぼり（5/5、こどもの日、屋外の左寄りに立てる）
// -----------------------------------------------------------------------
// 1匹の鯉のぼり（pxを頭側、+方向に尾がなびく）
void drawCarpStreamer(int16_t px, int16_t py, int16_t len, int16_t r, uint16_t color, int8_t wave) {
  int16_t tipY = py + wave;
  spr.fillTriangle(px, py - r, px, py + r, (int16_t)(px + len), tipY, color);
  spr.drawLine(px, py - r, (int16_t)(px + len), tipY, TFT_BLACK);
  spr.drawLine(px, py + r, (int16_t)(px + len), tipY, TFT_BLACK);
  spr.fillCircle((int16_t)(px + 3), py, 1, TFT_WHITE);   // 目
  spr.drawPixel((int16_t)(px + 3), py, TFT_BLACK);
  spr.drawLine((int16_t)(px + len), (int16_t)(tipY - 2), (int16_t)(px + len + 3), tipY, TFT_BLACK);  // 尾びれ
  spr.drawLine((int16_t)(px + len), (int16_t)(tipY + 2), (int16_t)(px + len + 3), tipY, TFT_BLACK);
}

void drawKoinobori(int16_t x, int16_t groundY, uint8_t f) {
  const int16_t poleTop = 20;
  spr.drawFastVLine(x, poleTop, (int16_t)(groundY - poleTop), 0x8410);  // 支柱
  spr.fillCircle(x, (int16_t)(poleTop - 3), 2, 0xFFE0);                  // 先端の玉

  int8_t wave = ((f & 1) ? 2 : -2);  // 風になびく動き
  drawCarpStreamer(x, (int16_t)(poleTop + 4),  16, 5, TFT_BLACK,  wave);  // 真鯉
  drawCarpStreamer(x, (int16_t)(poleTop + 15), 13, 4, 0xF800,    -wave);  // 緋鯉
  drawCarpStreamer(x, (int16_t)(poleTop + 24), 10, 3, 0x07FF,    wave);  // 子鯉
}

// -----------------------------------------------------------------------
// 季節イベント: ハロウィン地面（10/31の夜、オレンジ×紫のしまもよう）
// -----------------------------------------------------------------------
void drawHalloweenGroundStripes(int16_t groundY) {
  const uint16_t C_ORANGE = 0xFC60;
  const uint16_t C_PURPLE = 0x780F;
  const int16_t  STRIPE_W = 12;
  for (int16_t x = 0; x < W; x += STRIPE_W) {
    uint16_t c = (((x / STRIPE_W) & 1) == 0) ? C_ORANGE : C_PURPLE;
    spr.fillRect(x, groundY, STRIPE_W, H - groundY, c);
  }
}

// -----------------------------------------------------------------------
// 季節イベント: 雨（6月のランダムな日、太陽・月の代わりに曇り空+雨）
// -----------------------------------------------------------------------
void drawRainClouds() {
  const uint16_t C_CLOUD_LT = 0xDEFB;
  const uint16_t C_CLOUD_DK = 0xB596;
  spr.fillEllipse( 36, 14, 16, 7, C_CLOUD_LT);
  spr.fillEllipse( 50, 18, 13, 6, C_CLOUD_DK);
  spr.fillEllipse(100, 10, 18, 8, C_CLOUD_LT);
  spr.fillEllipse(118, 16, 14, 6, C_CLOUD_DK);
  spr.fillEllipse(165, 13, 16, 7, C_CLOUD_LT);
  spr.fillEllipse(180, 18, 12, 6, C_CLOUD_DK);
}

void drawRainfall(uint32_t now) {
  const int N = 24;
  const uint16_t C_RAIN = 0x5ABF;
  uint32_t s = 24680u;
  for (int i = 0; i < N; i++) {
    s = s * 1664525u + 1013904223u;
    int16_t sx     = (int16_t)((s >> 16) % W);
    s = s * 1664525u + 1013904223u;
    uint32_t phase = (s >> 16) % H;
    int16_t sy     = (int16_t)((phase + now / 12 + (uint32_t)i * 5) % H);
    spr.drawLine(sx, sy, (int16_t)(sx - 2), (int16_t)(sy + 6), C_RAIN);
  }
}

// -----------------------------------------------------------------------
// 屋外シーン（外に出たとき）
// -----------------------------------------------------------------------
void drawOutside() {
  // 外にいるとき menuVisible は常に false
  bool isDay     = (currentHour >= 6  && currentHour < 17);
  bool isEvening = (currentHour >= 17 && currentHour < 19);
  bool isNight   = (!isDay && !isEvening);

  // 季節イベント判定（デバッグコマンド SEASONxxx で強制表示可、実際のRTCは変更しない）
  bool    overrideActive = (debugSeasonMonth >= 0);
  uint8_t effMonth = overrideActive ? (uint8_t)debugSeasonMonth : currentMonth;
  uint8_t effDay   = (debugSeasonDay >= 0) ? (uint8_t)debugSeasonDay : currentDay;
  bool effIsDay = isDay, effIsEvening = isEvening, effIsNight = isNight;
  if (debugSeasonForceNight)      { effIsDay = false; effIsEvening = false; effIsNight = true; }
  else if (debugSeasonForceDay)   { effIsDay = true;  effIsEvening = false; effIsNight = false; }

  // 12月: 24日は確定で雪+サンタ、それ以外はその日ごとの抽選フラグ(seasonSnowToday)次第
  bool isDecSnowDay     = overrideActive ? (effMonth == 12)
                                          : (effMonth == 12 && (effDay == 24 || seasonSnowToday));
  bool isSnowingNight   = effIsNight && isDecSnowDay;
  bool isXmasNight      = effIsNight && effMonth == 12 && effDay == 24;
  bool isFireworksNight = effIsNight && effMonth == 8;
  bool isSeptemberNight = effIsNight && effMonth == 9;
  bool isHalloweenNight = effIsNight && effMonth == 10 && effDay == 31;
  // 4月: その日ごとの抽選フラグ(seasonSakuraToday)が立った日の昼だけ桜が降る
  bool isSakuraDay      = overrideActive ? (effIsDay && effMonth == 4)
                                          : (effIsDay && effMonth == 4 && seasonSakuraToday);
  // 6月: その日ごとの抽選フラグ(seasonRainToday)が立った日は一日中（昼夜問わず）雨
  bool isRainyDay        = overrideActive ? (effMonth == 6)
                                           : (effMonth == 6 && seasonRainToday);

  const uint16_t C_SKY   = isRainyDay ? (effIsNight ? 0x6B6D : 0xA534)
                                       : (effIsDay ? 0x867D : effIsEvening ? 0xFCA0 : 0x0010);
  uint16_t       C_GRASS = 0x0560;
  if (isSeptemberNight) C_GRASS = 0x8560;   // 9月の夜は地面が少し黄色っぽく
  if (isSnowingNight)   C_GRASS = 0xE7FF;   // 雪が降る夜は地面が白く（雪化粧）
  const uint16_t C_HILL  = effIsNight ? 0x0200 : 0x0380;
  const uint16_t C_TREE  = effIsNight ? 0x0200 : 0x0400;
  const uint16_t C_TRUNK = effIsNight ? 0x2104 : 0xC508;
  const uint16_t C_WALL  = effIsNight ? 0xAD55 : 0xEF5D;  // 外壁（クリーム）
  const uint16_t C_WOOD  = 0xC508;
  const uint16_t C_DARK  = 0x7A03;
  const int16_t  GROUND_Y = 102;
  const int16_t  WALL_X   = 184;  // 外壁の左端X（右寄せ）

  // 空（全体）
  spr.fillRect(0, 0, W, H, C_SKY);

  // 太陽または月（左上）。雨の日は曇り空のため太陽・月どちらも出さない
  if (isRainyDay) {
    drawRainClouds();
  } else if (effIsDay) {
    spr.fillCircle(28, 18, 7, 0xFFE0);
    spr.drawCircle(28, 18, 7, 0xFCA0);
  } else if (effIsEvening) {
    spr.fillCircle(28, 20, 8, 0xFCC0);
    spr.drawCircle(28, 20, 8, 0xF800);
  } else if (effMonth == 9) {
    // 9月の夜は満月（大きめ・欠けなし）
    spr.fillCircle(26, 16, 9, 0xFFE0);
    spr.drawCircle(26, 16, 9, 0xFCA0);
    spr.drawPixel(55, 18, TFT_WHITE);
    spr.drawPixel(80, 10, 0xC618);
    spr.drawPixel(108, 28, TFT_WHITE);
  } else if (isHalloweenNight) {
    // 10/31の夜は月の代わりにかぼちゃ（ジャック・オー・ランタン）
    const int16_t mx = 26, my = 16, mr = 7;
    spr.fillCircle(mx, my, mr, 0xFC60);                                    // オレンジ本体
    spr.drawFastVLine(mx - 3, my - mr + 2, mr * 2 - 4, 0xFB00);            // 縦の溝
    spr.drawFastVLine(mx + 3, my - mr + 2, mr * 2 - 4, 0xFB00);
    spr.fillRect(mx - 1, my - mr - 2, 3, 3, 0x0400);                       // 緑のへた
    spr.fillTriangle(mx - 4, my - 2, mx - 1, my - 2, mx - 3, my + 1, TFT_BLACK);  // 左目
    spr.fillTriangle(mx + 1, my - 2, mx + 4, my - 2, mx + 3, my + 1, TFT_BLACK);  // 右目
    spr.fillTriangle(mx - 3, my + 3, mx + 3, my + 3, mx, my + 5, TFT_BLACK);      // 口
    spr.drawPixel(55, 18, TFT_WHITE);
    spr.drawPixel(80, 10, 0xC618);
    spr.drawPixel(108, 28, TFT_WHITE);
  } else {
    spr.fillCircle(24, 16, 5, 0xFFE0);
    spr.fillCircle(27, 13, 4, C_SKY);
    spr.drawPixel(55, 18, TFT_WHITE);
    spr.drawPixel(80, 10, 0xC618);
    spr.drawPixel(108, 28, TFT_WHITE);
  }

  // ===== 季節イベント: 花火（8月の夜）/ サンタの影（12/24の夜）=====
  if (isFireworksNight) updateAndDrawFireworks(millis());
  else if (isXmasNight) updateAndDrawSanta(millis());

  // 丘（芝生より前に描いて地面で下半分を隠す → 自然な丘シルエット）
  spr.fillEllipse( 50, GROUND_Y + 8, 44, 22, C_HILL);
  spr.fillEllipse(128, GROUND_Y + 6, 40, 18, C_HILL);

  // 地面（丘の下半分を覆う）
  if (isHalloweenNight) drawHalloweenGroundStripes(GROUND_Y);
  else                  spr.fillRect(0, GROUND_Y, W, H - GROUND_Y, C_GRASS);
  spr.drawFastHLine(0, GROUND_Y, W, effIsNight ? 0x0340 : 0x0440);

  // ===== 畑（地面に埋め込まれた土の区画）=====
  drawFarmPlot(appMode == MODE_OUTSIDE_HATA || appMode == MODE_HATA_EIYOU);

  // 木（左端）
  spr.fillRect(14, GROUND_Y - 26, 4, 26, C_TRUNK);
  spr.fillTriangle(6,  GROUND_Y - 24, 24, GROUND_Y - 24, 16, GROUND_Y - 48, C_TREE);
  spr.fillTriangle(8,  GROUND_Y - 16, 22, GROUND_Y - 16, 15, GROUND_Y - 36, C_TREE);

  // ===== 季節イベント: こいのぼり（5/5、こどもの日）=====
  if (isChildrensDayNow()) drawKoinobori(45, GROUND_Y, animF);

  // ===== ポスト（地面に接するまで）=====
  const int16_t PX = 163, PY = 79, PW = 14, PH = 12;
  const int16_t PCOL_X = PX + PW / 2 - 1;
  spr.fillRect(PCOL_X, PY + PH, 3, GROUND_Y - (PY + PH), 0x8410);
  spr.drawRect(PCOL_X, PY + PH, 3, GROUND_Y - (PY + PH), C_DARK);
  spr.fillRoundRect(PX, PY, PW, PH, 2, 0xF800);
  spr.drawRoundRect(PX, PY, PW, PH, 2, C_DARK);
  spr.drawFastHLine(PX + 2, PY + 4, PW - 4, C_DARK);
  spr.drawFastHLine(PX + 2, PY + 5, PW - 4, C_DARK);
  spr.fillRect(PX + 2, PY + 7, PW - 4, 4, TFT_WHITE);

  // ===== 外壁（地面ラインまで）=====
  spr.fillRect(WALL_X, 0, W - WALL_X, GROUND_Y, C_WALL);
  spr.drawFastVLine(WALL_X, 0, GROUND_Y, C_DARK);
  for (int ry = 14; ry < GROUND_Y; ry += 10) {
    spr.drawFastHLine(WALL_X + 1, ry, W - WALL_X - 1, effIsNight ? 0xA514 : 0xD6BA);
  }
  spr.drawFastHLine(WALL_X, GROUND_Y - 1, W - WALL_X, C_DARK);

  // ===== 玄関ドア（小さめ、底がGROUND_Yに接する）=====
  const int16_t DW = 18, DH = 52, DX = 197, DY = GROUND_Y - DH;
  drawOutsideDoorVariant(DX, DY, DW, DH, equippedFurn[1]);

  // ===== 選択ハイライト（黄色二重枠）=====
  if (appMode == MODE_OUTSIDE_DOOR) {
    spr.drawRect(DX - 4, DY - 3, DW + 8, DH + 3, 0xFFE0);
    spr.drawRect(DX - 5, DY - 4, DW + 10, DH + 4, 0xFFE0);
  } else if (appMode == MODE_OUTSIDE_POST) {
    spr.drawRect(PX - 2, PY - 2, PW + 4, PH + 2, 0xFFE0);
    spr.drawRect(PX - 3, PY - 3, PW + 6, PH + 3, 0xFFE0);
  }

  // ===== 取引マン =====
  if (traderPresent) {
    drawTrader(60, GROUND_Y, animF, appMode == MODE_OUTSIDE_TRADER);
  }
  // ===== 野菜買取マン =====
  if (buyerPresent) {
    drawBuyer(110, GROUND_Y, animF, appMode == MODE_OUTSIDE_BUYER);
  }
  // ===== 節分の鬼（2/3）=====
  const int16_t ONI_X = 140;
  if (isSetsubunDayNow()) {
    drawOni(ONI_X, GROUND_Y, animF, appMode == MODE_OUTSIDE_ONI);
    bool oniHasSpeech = (oniSpeech != nullptr) && (millis() < oniSpeechEnd);
    if (!oniHasSpeech) oniSpeech = nullptr;
    if (oniHasSpeech) drawBubbleBox(spr, ONI_X, GROUND_Y, oniSpeech);
  }

  // ===== 季節イベント: 雪（12月の夜、手前に重ねて降らせる）/ 桜（4月の昼）/ 雨（6月）=====
  if (isSnowingNight) drawSnowfall(millis());
  if (isSakuraDay)    drawSakuraPetals(millis(), GROUND_Y);
  if (isRainyDay)     drawRainfall(millis());
}

// -----------------------------------------------------------------------
// キャラクター
// -----------------------------------------------------------------------
void drawPet(M5Canvas& c, int16_t x, int16_t y, uint8_t f, bool speaking, bool idling) {
  int16_t cy    = y + (idling ? ((f & 1) ? -1 : 0) : 0);
  int8_t  lEarY = idling ? ((f & 1) ? -2 : 0) : ((f & 1) ? -2 : 0);
  int8_t  rEarY = idling ? lEarY                : ((f & 1) ?  0 : -2);
  uint16_t bc   = PET_BODY_COLORS[petColorIdx];
  uint16_t ec   = PET_EAR_COLORS[petColorIdx];

  c.fillEllipse(x - 11, cy - 1 + lEarY, 7, 5, ec);
  c.drawEllipse(x - 11, cy - 1 + lEarY, 7, 5, TFT_BLACK);
  c.fillEllipse(x + 11, cy - 1 + rEarY, 7, 5, ec);
  c.drawEllipse(x + 11, cy - 1 + rEarY, 7, 5, TFT_BLACK);

  c.fillEllipse(x, cy, 14, 9, bc);
  c.drawEllipse(x, cy, 14, 9, TFT_BLACK);

  const int8_t tX[5]    = { -7, -3, 0, 3, 7 };
  const int8_t tEndX[5] = { -9, -4, 0, 4, 9 };
  for (int i = 0; i < 5; i++) {
    int8_t wave = ((f + i) & 1) ? 1 : -1;
    c.drawLine(x + tX[i], cy + 9, x + tEndX[i] + wave, cy + 16, TFT_BLACK);
  }
  if (petDizzy) {
    // ×目
    c.drawLine(x - 5, cy - 4, x - 3, cy - 2, TFT_BLACK);
    c.drawLine(x - 5, cy - 2, x - 3, cy - 4, TFT_BLACK);
    c.drawLine(x + 2, cy - 4, x + 4, cy - 2, TFT_BLACK);
    c.drawLine(x + 2, cy - 2, x + 4, cy - 4, TFT_BLACK);
    // グネグネ口
    c.drawPixel(x - 2, cy + 1, TFT_BLACK);
    c.drawPixel(x - 1, cy + 2, TFT_BLACK);
    c.drawPixel(x,     cy + 1, TFT_BLACK);
    c.drawPixel(x + 1, cy + 2, TFT_BLACK);
    // 目まい星（animFで回転、+クロス形）
    const int8_t sx[4] = { -12, -7, 12, 7 };
    const int8_t sy[4] = {  -7, -14, -7, -14 };
    uint8_t si = f & 3;
    int16_t x1 = x + sx[si],       y1 = cy + sy[si];
    int16_t x2 = x + sx[(si+2)&3], y2 = cy + sy[(si+2)&3];
    c.drawFastHLine(x1 - 1, y1,     3, 0xFFE0);
    c.drawFastVLine(x1,     y1 - 1, 3, 0xFFE0);
    c.drawFastHLine(x2 - 1, y2,     3, 0xFFE0);
    c.drawFastVLine(x2,     y2 - 1, 3, 0xFFE0);
  } else {
    c.drawFastVLine(x - 4, cy - 3, 3, TFT_BLACK);
    c.drawFastVLine(x + 3, cy - 3, 3, TFT_BLACK);
    if (speaking) {
      c.fillRect(x - 1, cy + 1, 2, 3, TFT_BLACK);
    } else {
      c.drawFastHLine(x - 1, cy + 1, 2, TFT_BLACK);
    }
  }

  // ぼうし
  if (equippedHat == 0) {
    c.fillRect(x - 5, cy - 18, 10, 8, 0x2124);
    c.fillRect(x - 8, cy - 11, 16, 3, 0x2124);
    c.drawRect(x - 5, cy - 18, 10, 8, TFT_BLACK);
    c.drawRect(x - 8, cy - 11, 16, 3, TFT_BLACK);
    c.drawFastHLine(x - 5, cy - 11, 10, 0x4A49);
    c.fillCircle(x, cy - 18, 1, TFT_WHITE);
  } else if (equippedHat == 1) {
    c.fillRect(x - 4, cy - 21, 8, 10, TFT_BLACK);
    c.fillRect(x - 7, cy - 12, 14, 2, TFT_BLACK);
    c.drawRect(x - 4, cy - 21, 8, 10, 0x4208);
    c.drawFastHLine(x - 4, cy - 12, 8, 0xFFE0);
  } else if (equippedHat == 2) {
    c.fillEllipse(x - 5, cy - 12, 4, 3, 0xF81F);
    c.fillEllipse(x + 5, cy - 12, 4, 3, 0xF81F);
    c.drawEllipse(x - 5, cy - 12, 4, 3, 0xA000);
    c.drawEllipse(x + 5, cy - 12, 4, 3, 0xA000);
    c.fillCircle(x, cy - 12, 2, 0xF800);
  } else if (equippedHat == 3) {
    // むぎわらぼうし
    c.fillRect(x - 3, cy - 17, 6, 5, 0xD640);
    c.fillRect(x - 10, cy - 13, 20, 3, 0xD640);
    c.drawRect(x - 3, cy - 17, 6, 5, TFT_BLACK);
    c.drawRect(x - 10, cy - 13, 20, 3, TFT_BLACK);
    c.drawFastHLine(x - 3, cy - 13, 6, 0xA500);
  } else if (equippedHat == 4) {
    // たびがさ（円錐形の笠）
    c.fillTriangle(x - 13, cy - 12, x + 13, cy - 12, x, cy - 28, 0xD640);
    c.drawFastHLine(x - 13, cy - 12, 26, TFT_BLACK);
    c.drawLine(x - 13, cy - 12, x, cy - 28, TFT_BLACK);
    c.drawLine(x + 13, cy - 12, x, cy - 28, TFT_BLACK);
    c.drawLine(x - 7, cy - 12, x - 2, cy - 28, 0xA500);
    c.drawLine(x + 7, cy - 12, x + 2, cy - 28, 0xA500);
  } else if (equippedHat == 5) {
    // トマトぼうし（赤い丸帽子＋緑のヘタ）
    c.fillRect(x - 11, cy - 14, 22, 3, 0xF800);
    c.drawRect(x - 11, cy - 14, 22, 3, TFT_BLACK);
    c.fillCircle(x, cy - 21, 9, 0xF800);
    c.drawCircle(x, cy - 21, 9, TFT_BLACK);
    c.fillRect(x - 2, cy - 31, 5, 5, 0x07E0);
    c.fillRect(x - 7, cy - 30, 4, 4, 0x07E0);
    c.fillRect(x + 4, cy - 30, 4, 4, 0x07E0);
  } else if (equippedHat == 6) {
    // にんじんぼうし（オレンジ三角形＋緑の葉）
    c.fillTriangle(x - 9, cy - 12, x + 9, cy - 12, x, cy - 30, 0xFC60);
    c.drawLine(x - 9, cy - 12, x, cy - 30, TFT_BLACK);
    c.drawLine(x + 9, cy - 12, x, cy - 30, TFT_BLACK);
    c.drawFastHLine(x - 9, cy - 12, 18, TFT_BLACK);
    c.fillEllipse(x - 5, cy - 33, 3, 5, 0x07E0);
    c.fillEllipse(x,     cy - 34, 3, 5, 0x07E0);
    c.fillEllipse(x + 5, cy - 33, 3, 5, 0x07E0);
    c.drawEllipse(x - 5, cy - 33, 3, 5, TFT_BLACK);
    c.drawEllipse(x,     cy - 34, 3, 5, TFT_BLACK);
    c.drawEllipse(x + 5, cy - 33, 3, 5, TFT_BLACK);
  } else if (equippedHat == 7) {
    // わかめかんむり（緑のバンド＋わかめ3本）
    c.fillRect(x - 11, cy - 14, 22, 4, 0x07E0);
    c.drawRect(x - 11, cy - 14, 22, 4, TFT_BLACK);
    c.fillEllipse(x - 7, cy - 20, 3, 6, 0x07E0);
    c.drawEllipse(x - 7, cy - 20, 3, 6, TFT_BLACK);
    c.fillEllipse(x,     cy - 22, 3, 6, 0x2D60);
    c.drawEllipse(x,     cy - 22, 3, 6, TFT_BLACK);
    c.fillEllipse(x + 7, cy - 20, 3, 6, 0x07E0);
    c.drawEllipse(x + 7, cy - 20, 3, 6, TFT_BLACK);
  } else if (equippedHat == 8) {
    // ハーブかんむり（茶色バンド＋3色の花）
    c.fillRect(x - 11, cy - 14, 22, 4, 0xA514);
    c.drawRect(x - 11, cy - 14, 22, 4, TFT_BLACK);
    c.fillCircle(x - 7, cy - 21, 5, 0xD81F);
    c.drawCircle(x - 7, cy - 21, 5, TFT_BLACK);
    c.fillCircle(x - 7, cy - 21, 2, 0xFFE0);
    c.fillCircle(x,     cy - 23, 5, 0xFFE0);
    c.drawCircle(x,     cy - 23, 5, TFT_BLACK);
    c.fillCircle(x,     cy - 23, 2, 0xFD20);
    c.fillCircle(x + 7, cy - 21, 5, 0xFFFF);
    c.drawCircle(x + 7, cy - 21, 5, TFT_BLACK);
    c.fillCircle(x + 7, cy - 21, 2, 0xF81F);
  } else if (equippedHat == 9) {
    // おにのツノ（節分の鬼からもらえる、クリーム色の角2本）
    c.fillTriangle(x - 6, cy - 11, x - 2, cy - 11, x - 5, cy - 20, 0xFFF0);
    c.drawLine(x - 6, cy - 11, x - 5, cy - 20, TFT_BLACK);
    c.drawLine(x - 2, cy - 11, x - 5, cy - 20, TFT_BLACK);
    c.fillTriangle(x + 2, cy - 11, x + 6, cy - 11, x + 5, cy - 20, 0xFFF0);
    c.drawLine(x + 2, cy - 11, x + 5, cy - 20, TFT_BLACK);
    c.drawLine(x + 6, cy - 11, x + 5, cy - 20, TFT_BLACK);
  }

  // からだアクセサリー
  if (equippedBody == 0) {
    c.fillEllipse(x - 4, cy + 2, 3, 2, 0xF81F);
    c.fillEllipse(x + 4, cy + 2, 3, 2, 0xF81F);
    c.fillCircle(x, cy + 2, 2, 0xF800);
  } else if (equippedBody == 1) {
    c.fillRect(x - 10, cy + 1, 20, 3, 0xA200);
    c.drawRect(x - 10, cy + 1, 20, 3, TFT_BLACK);
    c.fillRect(x - 1, cy, 2, 4, 0xFFE0);
  } else if (equippedBody == 2) {
    c.drawLine(x - 9, cy - 3, x + 2, cy + 6, 0x8420);
    c.fillRect(x + 1, cy + 4, 8, 6, 0xFD20);
    c.drawRect(x + 1, cy + 4, 8, 6, TFT_BLACK);
  } else if (equippedBody == 3) {
    // むしかご
    c.drawLine(x + 4, cy - 3, x + 9, cy - 2, 0x8420);
    c.fillRoundRect(x + 8, cy - 5, 9, 9, 2, 0x9EF7);
    c.drawRoundRect(x + 8, cy - 5, 9, 9, 2, 0x6B40);
    c.drawFastVLine(x + 11, cy - 5, 9, 0x6B40);
    c.drawFastVLine(x + 14, cy - 5, 9, 0x6B40);
  } else if (equippedBody == 4) {
    // ひょうたん（腰から吊るした瓢箪）
    c.drawLine(x - 9, cy - 4, x - 7, cy, 0x8420);
    c.fillEllipse(x - 8, cy + 2, 3, 3, 0x8BE0);
    c.drawEllipse(x - 8, cy + 2, 3, 3, TFT_BLACK);
    c.fillEllipse(x - 8, cy + 7, 4, 4, 0x8BE0);
    c.drawEllipse(x - 8, cy + 7, 4, 4, TFT_BLACK);
    c.fillRect(x - 10, cy + 4, 5, 2, 0x8BE0);
    c.drawFastHLine(x - 10, cy + 4, 5, TFT_BLACK);
    c.drawFastHLine(x - 10, cy + 5, 5, TFT_BLACK);
    c.drawFastVLine(x - 10, cy + 4, 2, TFT_BLACK);
    c.drawFastVLine(x - 6, cy + 4, 2, TFT_BLACK);
  } else if (equippedBody == 5) {
    // ブルーベリーネック（首元に5粒の濃紫）
    for (int bi = 0; bi < 5; bi++) {
      int16_t bx = x - 8 + bi * 4;
      c.fillCircle(bx, cy + 2, 3, 0x180F);
      c.drawCircle(bx, cy + 2, 3, TFT_BLACK);
      c.fillCircle(bx - 1, cy + 1, 1, 0x39BF);
    }
  } else if (equippedBody == 6) {
    // いちごブローチ（左胸）
    c.fillTriangle(x - 9, cy, x - 3, cy, x - 6, cy + 7, 0xF800);
    c.drawLine(x - 9, cy, x - 6, cy + 7, TFT_BLACK);
    c.drawLine(x - 3, cy, x - 6, cy + 7, TFT_BLACK);
    c.drawFastHLine(x - 9, cy, 6, TFT_BLACK);
    c.fillTriangle(x - 9, cy, x - 7, cy - 3, x - 5, cy, 0x07E0);
    c.fillTriangle(x - 7, cy, x - 5, cy - 3, x - 3, cy, 0x07E0);
    c.fillCircle(x - 8, cy + 3, 1, 0xFF9F);
  } else if (equippedBody == 7) {
    // さくらんぼペンダント（胸から2粒）
    c.drawLine(x - 2, cy - 2, x - 5, cy + 5, 0x2D00);
    c.drawLine(x + 2, cy - 2, x + 5, cy + 5, 0x2D00);
    c.drawLine(x - 2, cy - 2, x + 2, cy - 2, 0x2D00);
    c.fillCircle(x - 6, cy + 8, 4, 0xC800);
    c.drawCircle(x - 6, cy + 8, 4, TFT_BLACK);
    c.fillCircle(x + 6, cy + 8, 4, 0xC800);
    c.drawCircle(x + 6, cy + 8, 4, TFT_BLACK);
    c.fillCircle(x - 8, cy + 6, 1, 0xFF9F);
    c.fillCircle(x + 4, cy + 6, 1, 0xFF9F);
  }

  // おまもり（右上に浮かぶチャーム）
  if (equippedOmamori >= 0) {
    uint16_t cc  = OMAMORI_COLORS[equippedOmamori];
    int16_t  cx  = x + 15;
    int16_t  ccy = cy - 18 + ((f & 1) ? -1 : 0);
    c.drawLine(x + 5, cy - 8, cx, ccy + 5, 0xA534);
    c.fillTriangle(cx, ccy - 5, cx - 4, ccy, cx + 4, ccy, cc);
    c.fillTriangle(cx - 4, ccy, cx + 4, ccy, cx, ccy + 5, cc);
    c.drawLine(cx, ccy-5, cx-4, ccy, TFT_BLACK);
    c.drawLine(cx, ccy-5, cx+4, ccy, TFT_BLACK);
    c.drawLine(cx-4, ccy, cx, ccy+5, TFT_BLACK);
    c.drawLine(cx+4, ccy, cx, ccy+5, TFT_BLACK);
  }
}

// -----------------------------------------------------------------------
// ショップ用：縮小メインキャラ（floorY = 足先Y座標）
// -----------------------------------------------------------------------
void drawShopPet(int16_t x, int16_t floorY, uint8_t f) {
  // tentacles end at cy+11 → cy = floorY-11
  int16_t cy  = floorY - 11 + ((f & 1) ? -1 : 0);  // idle bob
  uint16_t bc = PET_BODY_COLORS[petColorIdx];
  uint16_t ec = PET_EAR_COLORS[petColorIdx];

  // ears (idling: 両耳同時に上下)
  int8_t earDY = (f & 1) ? -2 : 0;
  spr.fillEllipse(x - 7, cy - 1 + earDY, 5, 3, ec);
  spr.drawEllipse(x - 7, cy - 1 + earDY, 5, 3, TFT_BLACK);
  spr.fillEllipse(x + 7, cy - 1 + earDY, 5, 3, ec);
  spr.drawEllipse(x + 7, cy - 1 + earDY, 5, 3, TFT_BLACK);

  // body (9×6、オリジナルより小さめ)
  spr.fillEllipse(x, cy, 9, 6, bc);
  spr.drawEllipse(x, cy, 9, 6, TFT_BLACK);

  // tentacles (5本、短め)
  const int8_t tX[5]    = { -6, -3, 0, 3, 6 };
  const int8_t tEndX[5] = { -7, -4, 0, 4, 7 };
  for (int i = 0; i < 5; i++) {
    int8_t wave = ((f + i) & 1) ? 1 : -1;
    spr.drawLine(x + tX[i], cy + 6, x + tEndX[i] + wave, cy + 11, TFT_BLACK);
  }

  // eyes
  spr.drawFastVLine(x - 3, cy - 2, 2, TFT_BLACK);
  spr.drawFastVLine(x + 2, cy - 2, 2, TFT_BLACK);

  // mouth
  spr.drawFastHLine(x - 1, cy + 1, 2, TFT_BLACK);
}

// -----------------------------------------------------------------------
// ショップ店員（金袋キャラ、floorY = 足先Y座標）
// -----------------------------------------------------------------------
void drawShopKeeper(int16_t x, int16_t floorY, uint8_t f) {
  const uint16_t BC   = 0xEF36;  // 黄色（金袋色）

  int16_t cy = floorY - 11 + ((f & 1) ? -1 : 0);  // idle bob

  // 足（body の下に隠れる部分は body で上書き）
  spr.fillRect(x - 7, cy + 5, 4, 7, BC);
  spr.drawRect(x - 7, cy + 5, 4, 7, TFT_BLACK);
  spr.fillRect(x + 2, cy + 5, 4, 7, BC);
  spr.drawRect(x + 2, cy + 5, 4, 7, TFT_BLACK);

  // body
  spr.fillEllipse(x, cy, 8, 8, BC);
  spr.drawEllipse(x, cy, 8, 8, TFT_BLACK);
  spr.fillRoundRect(x - 8, cy, 17, 9, 4, BC);
  spr.drawRoundRect(x - 8, cy, 17, 9, 4, TFT_BLACK);
  spr.drawFastHLine(x - 7, cy, 15, BC);
  spr.drawFastHLine(x - 7, cy + 1, 15, BC);
  spr.drawFastHLine(x - 7, cy + 2, 15, BC);

  // 首（袋の縛り目）
  spr.fillRect(x, cy - 12, 5, 5, BC);
  spr.drawRect(x, cy - 12, 5, 5, TFT_BLACK);

  // ノット（縛りひも）
  spr.fillRect(x, cy - 9, 5, 3, 0xF800);
 
  // 眼鏡（角フレーム）
  spr.fillRect(x - 6, cy - 4, 4, 3, TFT_WHITE);
  spr.drawRect(x - 6, cy - 4, 4, 3, TFT_BLACK);
  spr.fillRect(x, cy - 4, 4, 3, TFT_WHITE);
  spr.drawRect(x, cy - 4, 4, 3, TFT_BLACK);
  // ブリッジ
  spr.drawFastHLine(x - 2, cy - 3, 2, TFT_BLACK);

  // 口（∪型スマイル）
  spr.drawPixel(x - 4, cy, TFT_BLACK);
  spr.drawPixel(x - 3, cy + 1, TFT_BLACK);
  spr.drawPixel(x - 2, cy + 1, TFT_BLACK);
  spr.drawPixel(x - 1, cy + 1, TFT_BLACK);
}

// -----------------------------------------------------------------------
// レジ（floorY = 底面Y座標）
// -----------------------------------------------------------------------
void drawCashRegister(int16_t x, int16_t floorY) {
  const uint16_t C_BODY = 0x39C7;  // 中間グレー
  const uint16_t C_SCRN = 0x2104;  // 暗い（画面オフ色）
  const uint16_t C_LED  = 0x04E0;  // 緑LED
  const uint16_t C_KEYS = 0x2945;  // キーエリア

  // 本体
  spr.fillRect(x - 10, floorY - 23, 20, 23, C_BODY);
  spr.drawRect(x - 10, floorY - 23, 20, 23, TFT_BLACK);

  // 画面
  spr.fillRect(x - 8, floorY - 21, 16, 10, C_SCRN);
  spr.fillRect(x - 7, floorY - 20, 4, 3, C_LED);  // 緑インジケーター

  // キーエリア
  spr.fillRect(x - 8, floorY - 10, 16, 8, C_KEYS);
  // キー（3×2グリッド）
  for (int kx = 0; kx < 3; kx++) {
    for (int ky = 0; ky < 2; ky++) {
      spr.fillRect(x - 7 + kx * 5, floorY - 9 + ky * 4, 3, 2, 0x4208);
    }
  }
}

// -----------------------------------------------------------------------
// 野菜買取マン（x=中心X, y=GROUND_Y, f=animF, selected=選択中か）
// -----------------------------------------------------------------------
void drawBuyer(int16_t x, int16_t y, uint8_t f, bool selected) {
  int16_t bob = (f & 1) ? -1 : 0;

  // 足
  spr.fillRect(x - 4, y - 6, 3, 6, 0xC3A0);
  spr.drawRect(x - 4, y - 6, 3, 6, TFT_BLACK);
  spr.fillRect(x + 1, y - 6, 3, 6, 0xC3A0);
  spr.drawRect(x + 1, y - 6, 3, 6, TFT_BLACK);

  // 体（緑の服）
  int16_t by = y - 18 + bob;
  spr.fillEllipse(x, by, 9, 12, 0x2540);
  spr.drawEllipse(x, by, 9, 12, TFT_BLACK);
  // 白エプロン
  spr.fillRect(x - 4, by - 3, 9, 10, TFT_WHITE);
  spr.drawRect(x - 4, by - 3, 9, 10, TFT_BLACK);
  // エプロンひも
  spr.drawLine(x - 4, by - 3, x - 7, by - 10 + bob, TFT_BLACK);
  spr.drawLine(x + 4, by - 3, x + 7, by - 10 + bob, TFT_BLACK);

  // 買取バッグ（右脇）
  spr.fillRect(x + 9, by - 4 + bob, 8, 10, 0xC980);
  spr.drawRect(x + 9, by - 4 + bob, 8, 10, TFT_BLACK);
  spr.drawFastHLine(x + 9, by + bob, 8, 0xFFE0);

  // 頭
  int16_t hy = y - 30 + bob;
  spr.fillCircle(x, hy, 6, 0xFDE0);
  spr.drawCircle(x, hy, 6, TFT_BLACK);

  // 帽子（白い丸帽子＋緑リボン）
  spr.fillEllipse(x, hy - 6, 6, 5, TFT_WHITE);
  spr.drawEllipse(x, hy - 6, 6, 5, TFT_BLACK);
  spr.fillRect(x - 8, hy - 3, 16, 2, TFT_WHITE);
  spr.drawRect(x - 8, hy - 3, 16, 2, TFT_BLACK);
  spr.fillRect(x - 3, hy - 4, 6, 2, 0x07E0);  // 緑リボン

  // 目
  spr.drawFastVLine(x - 2, hy - 2, 2, TFT_BLACK);
  spr.drawFastVLine(x + 1, hy - 2, 2, TFT_BLACK);

  // 笑顔（∪型）
  spr.drawPixel(x - 3, hy + 1, TFT_BLACK);
  spr.drawPixel(x - 2, hy + 2, TFT_BLACK);
  spr.drawPixel(x - 1, hy + 2, TFT_BLACK);
  spr.drawPixel(x,     hy + 2, TFT_BLACK);
  spr.drawPixel(x + 1, hy + 1, TFT_BLACK);

  // 選択ハイライト
  if (selected) {
    spr.drawRect(x - 14, y - 37 + bob, 32, 38, 0xFFE0);
    spr.drawRect(x - 15, y - 38 + bob, 34, 40, 0xFFE0);
  }
}

// -----------------------------------------------------------------------
// 野菜買取マン通知バブル（室内ドア上用、緑色）
// -----------------------------------------------------------------------
void drawBuyerBubble(int16_t bx, int16_t by) {
  const int16_t BW = 16, BH = 12;
  const uint16_t BG = 0x07C0;  // 緑
  spr.fillRoundRect(bx, by, BW, BH, 2, BG);
  spr.drawRoundRect(bx, by, BW, BH, 2, TFT_BLACK);
  spr.fillTriangle(bx + 4, by + BH - 1, bx + 9, by + BH - 1, bx + 6, by + BH + 5, BG);
  spr.drawLine(bx + 4, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  spr.drawLine(bx + 9, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  // ¥アイコン
  spr.setFont(&fonts::Font0);
  spr.setTextColor(TFT_WHITE, BG);
  spr.drawString("$", bx + 4, by + 2);
}

// -----------------------------------------------------------------------
// 取引マン（x=中心X, y=GROUND_Y, f=animF, selected=選択中か）
// -----------------------------------------------------------------------
void drawTrader(int16_t x, int16_t y, uint8_t f, bool selected) {
  int16_t bob = (f & 1) ? -1 : 0;

  // 足
  spr.fillRect(x - 4, y - 6, 3, 6, 0x8400);
  spr.drawRect(x - 4, y - 6, 3, 6, TFT_BLACK);
  spr.fillRect(x + 1, y - 6, 3, 6, 0x8400);
  spr.drawRect(x + 1, y - 6, 3, 6, TFT_BLACK);

  // マント（台形）
  spr.fillTriangle(x - 9, y - 6, x + 9, y - 6, x - 6, y - 19 + bob, 0x5100);
  spr.fillTriangle(x - 9, y - 6, x + 9, y - 6, x + 6, y - 19 + bob, 0x5100);
  spr.fillRect(x - 6, y - 19 + bob, 12, 13, 0x5100);
  spr.drawLine(x - 9, y - 6, x - 6, y - 19 + bob, TFT_BLACK);
  spr.drawLine(x + 9, y - 6, x + 6, y - 19 + bob, TFT_BLACK);
  spr.drawFastHLine(x - 6, y - 19 + bob, 12, TFT_BLACK);

  // 荷物（右側）
  spr.fillRect(x + 7, y - 18 + bob, 7, 10, 0xC980);
  spr.drawRect(x + 7, y - 18 + bob, 7, 10, TFT_BLACK);
  spr.drawFastHLine(x + 7, y - 14 + bob, 7, 0xFFE0);

  // 頭
  int16_t hy = y - 24 + bob;
  spr.fillCircle(x, hy, 5, 0xFDE0);
  spr.drawCircle(x, hy, 5, TFT_BLACK);

  // 帽子（広つば）
  spr.fillRect(x - 3, hy - 8, 6, 5, 0x6200);
  spr.fillRect(x - 8, hy - 4, 16, 2, 0x6200);
  spr.drawRect(x - 3, hy - 8, 6, 5, TFT_BLACK);
  spr.drawRect(x - 8, hy - 4, 16, 2, TFT_BLACK);

  // 目
  spr.drawFastVLine(x - 2, hy - 1, 2, TFT_BLACK);
  spr.drawFastVLine(x + 1, hy - 1, 2, TFT_BLACK);

  // 選択ハイライト
  if (selected) {
    spr.drawRect(x - 12, y - 34 + bob, 28, 35, 0xFFE0);
    spr.drawRect(x - 13, y - 35 + bob, 30, 37, 0xFFE0);
  }
}

// -----------------------------------------------------------------------
// 取引マン通知バブル（室内ドア上用、オレンジ色）
// -----------------------------------------------------------------------
void drawTraderBubble(int16_t bx, int16_t by) {
  const int16_t BW = 16, BH = 12;
  const uint16_t BG = 0xFCC0;  // アンバー
  spr.fillRoundRect(bx, by, BW, BH, 2, BG);
  spr.drawRoundRect(bx, by, BW, BH, 2, TFT_BLACK);
  spr.fillTriangle(bx + 4, by + BH - 1, bx + 9, by + BH - 1, bx + 6, by + BH + 5, BG);
  spr.drawLine(bx + 4, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  spr.drawLine(bx + 9, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  // 人アイコン（頭+胴体+腕）
  spr.fillCircle(bx + 8, by + 3, 2, TFT_BLACK);
  spr.fillRect(bx + 6, by + 6, 4, 4, TFT_BLACK);
  spr.drawFastHLine(bx + 3, by + 7, 10, TFT_BLACK);
}

// -----------------------------------------------------------------------
// 節分の鬼（x=中心X, y=GROUND_Y, f=animF, selected=選択中か）
// -----------------------------------------------------------------------
void drawOni(int16_t x, int16_t y, uint8_t f, bool selected) {
  int16_t bob = (f & 1) ? -1 : 0;
  const uint16_t C_SKIN  = 0xF800;  // 赤鬼
  const uint16_t C_PANTS = 0xFC60;  // 虎柄（オレンジ地）

  // 足
  spr.fillRect(x - 5, y - 6, 4, 6, C_SKIN);
  spr.drawRect(x - 5, y - 6, 4, 6, TFT_BLACK);
  spr.fillRect(x + 1, y - 6, 4, 6, C_SKIN);
  spr.drawRect(x + 1, y - 6, 4, 6, TFT_BLACK);

  // 体
  int16_t by = y - 19 + bob;
  spr.fillEllipse(x, by, 10, 13, C_SKIN);
  spr.drawEllipse(x, by, 10, 13, TFT_BLACK);

  // 虎柄の腰巻
  spr.fillRect(x - 9, by + 4, 18, 8, C_PANTS);
  spr.drawRect(x - 9, by + 4, 18, 8, TFT_BLACK);
  spr.fillTriangle(x - 6, by + 6, x - 2, by + 6, x - 4, by + 11, TFT_BLACK);
  spr.fillTriangle(x + 2, by + 8, x + 6, by + 8, x + 4, by + 12, TFT_BLACK);

  // 頭
  int16_t hy = y - 32 + bob;
  spr.fillCircle(x, hy, 7, C_SKIN);
  spr.drawCircle(x, hy, 7, TFT_BLACK);

  // 角（2本、クリーム色）
  spr.fillTriangle(x - 6, hy - 5, x - 2, hy - 5, x - 5, hy - 14, 0xFFF0);
  spr.drawLine(x - 6, hy - 5, x - 5, hy - 14, TFT_BLACK);
  spr.drawLine(x - 2, hy - 5, x - 5, hy - 14, TFT_BLACK);
  spr.fillTriangle(x + 2, hy - 5, x + 6, hy - 5, x + 5, hy - 14, 0xFFF0);
  spr.drawLine(x + 2, hy - 5, x + 5, hy - 14, TFT_BLACK);
  spr.drawLine(x + 6, hy - 5, x + 5, hy - 14, TFT_BLACK);

  // 怒り眉
  spr.drawLine(x - 5, hy - 3, x - 1, hy - 1, TFT_BLACK);
  spr.drawLine(x + 1, hy - 1, x + 5, hy - 3, TFT_BLACK);

  // 目
  spr.fillCircle(x - 3, hy, 1, TFT_BLACK);
  spr.fillCircle(x + 3, hy, 1, TFT_BLACK);

  // 牙
  spr.fillTriangle(x - 3, hy + 3, x - 1, hy + 3, x - 2, hy + 6, TFT_WHITE);
  spr.fillTriangle(x + 1, hy + 3, x + 3, hy + 3, x + 2, hy + 6, TFT_WHITE);

  // 選択ハイライト
  if (selected) {
    spr.drawRect(x - 15, y - 47 + bob, 32, 48, 0xFFE0);
    spr.drawRect(x - 16, y - 48 + bob, 34, 50, 0xFFE0);
  }
}

// -----------------------------------------------------------------------
// 節分の鬼 通知バブル（室内ドア上用、赤色）
// -----------------------------------------------------------------------
void drawOniBubble(int16_t bx, int16_t by) {
  const int16_t BW = 16, BH = 12;
  const uint16_t BG = 0xF800;  // 赤
  spr.fillRoundRect(bx, by, BW, BH, 2, BG);
  spr.drawRoundRect(bx, by, BW, BH, 2, TFT_BLACK);
  spr.fillTriangle(bx + 4, by + BH - 1, bx + 9, by + BH - 1, bx + 6, by + BH + 5, BG);
  spr.drawLine(bx + 4, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  spr.drawLine(bx + 9, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  // 角アイコン
  spr.fillTriangle(bx + 4, by + 8, bx + 7, by + 8, bx + 5, by + 2, TFT_WHITE);
  spr.fillTriangle(bx + 9, by + 8, bx + 12, by + 8, bx + 11, by + 2, TFT_WHITE);
}

// -----------------------------------------------------------------------
// 吹き出し
// -----------------------------------------------------------------------
void drawBubbleBox(M5Canvas& c, int16_t x, int16_t y, const char* text) {
  c.setFont(&fonts::efontJA_12);
  int16_t cW = (int16_t)c.width();
  int16_t bw = (int16_t)max((int32_t)30, c.textWidth(text) + 12);
  int16_t bh = 18;
  int16_t bx = constrain((int16_t)(x - bw / 2), 2, (int16_t)(cW - bw - 2));
  int16_t topLimit = menuVisible ? (int16_t)(MENU_H + 2) : (int16_t)2;
  int16_t by = max(topLimit, (int16_t)(y - 14 - bh));
  c.fillRect(bx, by, bw, bh, TFT_WHITE);
  c.drawRect(bx, by, bw, bh, TFT_BLACK);
  int16_t tx = constrain(x, bx + 4, bx + bw - 5);
  c.fillTriangle(tx - 3, by + bh, tx + 3, by + bh, tx, by + bh + 5, TFT_WHITE);
  c.drawLine(tx - 3, by + bh, tx, by + bh + 5, TFT_BLACK);
  c.drawLine(tx + 3, by + bh, tx, by + bh + 5, TFT_BLACK);
  c.drawFastHLine(tx - 2, by + bh, 5, TFT_WHITE);
  c.setTextColor(TFT_BLACK, TFT_WHITE);
  c.drawString(text, bx + 6, by + 3);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面 共通ヘルパー
// -----------------------------------------------------------------------
void drawStandbyTitleBar(const char* title) {
  spr.fillRect(0, 0, W, 16, 0x2945);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, 0x2945);
  spr.drawString(title, (W - (int16_t)spr.textWidth(title)) / 2, 2);
}
void drawStandbyHint(uint16_t bgColor, uint16_t textColor) {
  spr.setFont(&fonts::Font2);
  spr.setTextColor(textColor, bgColor);
  const char* hint = "A or B: tap to wake";
  spr.drawString(hint, (W - (int16_t)spr.textWidth(hint)) / 2, H - 12);
}
// 部屋の中の待ち受け画面：メイン画面の部屋（drawRoom）は使わず、
// 床の横線1本だけのシンプルな別アングル構図にする。ヘッダー／下部ヒントは表示しない。
const int16_t STANDBY_FLOOR_Y = 112;

void drawStandbyIndoorBg() {
  spr.fillSprite(TFT_WHITE);
  spr.drawFastHLine(0, STANDBY_FLOOR_Y, W, TFT_BLACK);
}

// ねている系画面用：暗くした部屋
const uint16_t STANDBY_DARK_BG = 0x0010;
void drawStandbyIndoorBgDark() {
  spr.fillSprite(STANDBY_DARK_BG);
  spr.drawFastHLine(0, STANDBY_FLOOR_Y, W, 0x2945);
}

// アロマセラピー画面用：うっすらピンクの部屋
const uint16_t STANDBY_PINK_BG = 0xFF3C;
void drawStandbyIndoorBgPink() {
  spr.fillSprite(STANDBY_PINK_BG);
  spr.drawFastHLine(0, STANDBY_FLOOR_Y, W, TFT_BLACK);
}

// ねている系画面用：目を閉じた状態に上書きする（drawPet直後、idling=falseで呼んだ同じx,yを渡す）
void drawPetClosedEyes(int16_t x, int16_t y) {
  uint16_t bc = PET_BODY_COLORS[petColorIdx];
  spr.fillRect(x - 5, y - 4, 3, 4, bc);
  spr.fillRect(x + 2, y - 4, 3, 4, bc);
  spr.drawFastHLine(x - 5, y - 2, 3, TFT_BLACK);
  spr.drawFastHLine(x + 2, y - 2, 3, TFT_BLACK);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（昼ごはん／晩ごはん：テーブルについている）
// -----------------------------------------------------------------------
void drawStandbyMeal(bool isDinner) {
  drawStandbyIndoorBg();

  // テーブル（脚の先が床線につく）
  const uint16_t C_WOOD = 0xC508, C_DARK = 0x7A03;
  const int16_t  TBL_W = 60, TBL_H = 8, LEG_H = 14;
  const int16_t  TBL_X = 168 - TBL_W / 2;
  const int16_t  TBL_Y = STANDBY_FLOOR_Y - LEG_H - TBL_H;
  spr.fillRect(TBL_X, TBL_Y, TBL_W, TBL_H, C_WOOD);
  spr.drawRect(TBL_X, TBL_Y, TBL_W, TBL_H, C_DARK);
  spr.fillRect(TBL_X + 4,         TBL_Y + TBL_H, 4, LEG_H, C_DARK);
  spr.fillRect(TBL_X + TBL_W - 8, TBL_Y + TBL_H, 4, LEG_H, C_DARK);

  // お皿
  int16_t plateX = TBL_X + TBL_W / 2, plateY = TBL_Y - 3;
  spr.fillEllipse(plateX, plateY, 12, 4, TFT_WHITE);
  spr.drawEllipse(plateX, plateY, 12, 4, 0xC618);

  if (isDinner) {
    // カレー風（茶色のごはん盛り＋白米）
    spr.fillEllipse(plateX, plateY - 2, 8, 3, 0xA145);
    spr.fillEllipse(plateX - 4, plateY - 3, 4, 2, TFT_WHITE);
  } else {
    // おにぎり風
    spr.fillTriangle(plateX - 5, plateY, plateX + 5, plateY, plateX, plateY - 7, TFT_WHITE);
    spr.fillRect(plateX - 5, plateY - 1, 10, 2, 0x0200);
  }

  // ペット（テーブルの横に立ってごはん中、口をパクパク）
  bool mouthOpen = (animF & 1);
  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, mouthOpen, false);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（おふろ：浴槽につかっている）
// -----------------------------------------------------------------------
void drawStandbyBath() {
  const uint16_t C_WALL  = 0xAEDF;
  const uint16_t C_TILE  = 0x9DFF;
  const uint16_t C_FLOOR = 0x7BBF;
  const uint16_t C_TUB   = TFT_WHITE;
  const uint16_t C_WATER = 0x4DFF;

  spr.fillRect(0, 0, W, H, C_WALL);
  for (int16_t ty = 10; ty < H; ty += 16) spr.drawFastHLine(0, ty, W, C_TILE);
  for (int16_t tx = 0; tx < W; tx += 20)  spr.drawFastVLine(tx, 0, H, C_TILE);

  const int16_t FLOOR_Y = 105;
  spr.fillRect(0, FLOOR_Y, W, H - FLOOR_Y, C_FLOOR);
  spr.drawFastHLine(0, FLOOR_Y, W, 0x4A69);

  // 浴槽
  const int16_t TUB_X = 60, TUB_Y = 70, TUB_W = 120, TUB_H = 40;
  spr.fillRoundRect(TUB_X, TUB_Y, TUB_W, TUB_H, 10, C_TUB);
  spr.drawRoundRect(TUB_X, TUB_Y, TUB_W, TUB_H, 10, 0x8410);
  spr.fillRoundRect(TUB_X + 4, TUB_Y + 6, TUB_W - 8, TUB_H - 14, 8, C_WATER);

  // ペット（湯につかっている＝下半身を湯面で隠す）
  drawPet(spr, W / 2, TUB_Y + 6, animF, false, false);
  spr.fillRoundRect(TUB_X + 4, TUB_Y + 16, TUB_W - 8, TUB_H - 20, 6, C_WATER);

  // あわ
  spr.fillCircle(W / 2 - 20, TUB_Y + 10, 3, TFT_WHITE);
  spr.fillCircle(W / 2 - 14, TUB_Y + 6,  2, TFT_WHITE);
  spr.fillCircle(W / 2 + 18, TUB_Y + 8,  3, TFT_WHITE);
  spr.fillCircle(W / 2 + 24, TUB_Y + 13, 2, TFT_WHITE);

  // 湯気（animFで左右にゆらゆら）
  int8_t wob = (animF & 1) ? 1 : -1;
  for (int i = 0; i < 3; i++) {
    int16_t sx = (int16_t)(W / 2 - 24 + i * 24);
    spr.drawLine(sx, TUB_Y - 4,       sx + wob, TUB_Y - 14, 0xC618);
    spr.drawLine(sx + wob, TUB_Y - 14, sx,      TUB_Y - 24, 0xC618);
  }

}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（ねている：ふとんで寝ていてZzzが浮かぶ）
// -----------------------------------------------------------------------
void drawStandbySleep() {
  drawStandbyIndoorBgDark();

  // ふとん（下端が床線につく）
  const uint16_t C_FUTON  = 0x9D7F;
  const uint16_t C_EDGE   = 0x4A69;
  const uint16_t C_PILLOW = TFT_WHITE;
  const int16_t  BED_X = 60, BED_W = 80, BED_H = 22;
  const int16_t  BED_Y = STANDBY_FLOOR_Y - BED_H;
  spr.fillRoundRect(BED_X, BED_Y, BED_W, BED_H, 6, C_FUTON);
  spr.drawRoundRect(BED_X, BED_Y, BED_W, BED_H, 6, C_EDGE);

  // まくら
  spr.fillRoundRect(BED_X + 4, BED_Y + 3, 18, 12, 4, C_PILLOW);
  spr.drawRoundRect(BED_X + 4, BED_Y + 3, 18, 12, 4, 0xC618);

  // ペット（まくらの上で寝ている、布団を胸元まで掛けて下半身を隠す、目を閉じている）
  int16_t petX = BED_X + 13, petY = BED_Y + 2;
  drawPet(spr, petX, petY, animF, false, false);
  drawPetClosedEyes(petX, petY);
  int16_t blanketY = petY + 6;
  spr.fillRoundRect(BED_X + 3, blanketY, BED_W - 6, BED_Y + BED_H - 2 - blanketY, 6, C_FUTON);
  spr.drawFastHLine(BED_X + 3, blanketY, BED_W - 6, C_EDGE);

  // Zzz（ふわふわ浮かぶ、STANDBYNAPと同サイズ）
  int8_t zBob = (animF & 1) ? -2 : 0;
  spr.setFont(&fonts::Font2);
  spr.setTextColor(0xC618, STANDBY_DARK_BG);
  spr.drawString("Zzz", petX + 14, petY - 34 + zBob);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（9-11時抽選：日向ぼっこ／マンガ／お花）
// -----------------------------------------------------------------------
void drawStandbySunbath() {
  const uint16_t C_SKY = 0x867D, C_GRASS = 0x0560;
  spr.fillRect(0, 0, W, 95, C_SKY);
  spr.fillRect(0, 95, W, H - 95, C_GRASS);
  spr.drawFastHLine(0, 95, W, 0x0440);

  // 太陽＋陽射し
  const int16_t sx = 200, sy = 24;
  spr.fillCircle(sx, sy, 11, 0xFFE0);
  spr.drawCircle(sx, sy, 11, 0xFCA0);
  spr.drawLine(sx,      sy - 15, sx,      sy - 20, 0xFFE0);
  spr.drawLine(sx,      sy + 15, sx,      sy + 20, 0xFFE0);
  spr.drawLine(sx - 15, sy,      sx - 20, sy,      0xFFE0);
  spr.drawLine(sx + 15, sy,      sx + 20, sy,      0xFFE0);
  spr.drawLine(sx - 11, sy - 11, sx - 15, sy - 15, 0xFFE0);
  spr.drawLine(sx + 11, sy - 11, sx + 15, sy - 15, 0xFFE0);
  spr.drawLine(sx - 11, sy + 11, sx - 15, sy + 15, 0xFFE0);
  spr.drawLine(sx + 11, sy + 11, sx + 15, sy + 15, 0xFFE0);

  // レジャーシート
  spr.fillRoundRect(96, 99, 50, 13, 3, 0xF800);
  spr.drawRoundRect(96, 99, 50, 13, 3, 0xA000);

  drawPet(spr, 121, 95, animF, false, false);

}

void drawStandbyManga() {
  drawStandbyIndoorBg();

  // 本棚（背景）
  drawBookshelf(188, 15, 40, 75);

  // 積んであるマンガ（サティの左側）
  const int16_t stackX = 50, stackW = 18;
  const uint16_t stackColors[3] = { 0xF800, 0x07E0, 0x001F };
  int16_t sy = STANDBY_FLOOR_Y;
  for (int i = 0; i < 3; i++) {
    sy -= 5;
    spr.fillRect(stackX - stackW / 2, sy, stackW, 5, stackColors[i]);
    spr.drawRect(stackX - stackW / 2, sy, stackW, 5, TFT_BLACK);
  }

  // マンガ（床に置いて読んでいる、平らな本。サティとの距離を縮めた）
  const int16_t bw = 36, bh = 6;
  const int16_t bx = 122, by = STANDBY_FLOOR_Y - bh;
  spr.fillRoundRect(bx - bw / 2, by, bw, bh, 1, TFT_WHITE);
  spr.drawRoundRect(bx - bw / 2, by, bw, bh, 1, 0x4208);
  spr.drawFastVLine(bx, by, bh, 0x4208);
  spr.drawFastHLine(bx - bw / 2 + 3, by + 2, bw / 2 - 6, 0xC618);
  spr.drawFastHLine(bx + 3,          by + 2, bw / 2 - 6, 0xC618);

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

void drawStandbyFlower() {
  drawStandbyIndoorBg();

  // 植木鉢（鉢の下端が床線につく）
  const int16_t PX = 168, POT_H = 14;
  const int16_t PY = STANDBY_FLOOR_Y - POT_H;
  spr.fillRect(PX - 12, PY - 2, 24, 4, 0xC56B);
  spr.drawRect(PX - 12, PY - 2, 24, 4, 0x8000);
  spr.fillRoundRect(PX - 10, PY, 20, POT_H, 2, 0xC56B);
  spr.drawRoundRect(PX - 10, PY, 20, POT_H, 2, 0x8000);

  spr.drawFastVLine(PX, PY - 14, 12, 0x07E0);
  spr.fillCircle(PX, PY - 16, 5, 0xF81F);
  spr.drawCircle(PX, PY - 16, 5, 0xA000);
  spr.fillCircle(PX, PY - 16, 2, 0xFFE0);

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（13-16時抽選：昼寝／運動／おやつ）
// -----------------------------------------------------------------------
void drawStandbyNap() {
  drawStandbyIndoorBg();

  const int16_t cx = 120, cy = STANDBY_FLOOR_Y - 16;
  drawPet(spr, cx, cy, animF, false, false);
  drawPetClosedEyes(cx, cy);

  int8_t zBob = (animF & 1) ? -2 : 0;
  spr.setFont(&fonts::Font2);
  spr.setTextColor(0xC618, TFT_WHITE);
  spr.drawString("zzz", cx + 20, cy - 26 + zBob);
}

void drawStandbyExercise() {
  drawStandbyIndoorBg();

  // ダンベル（サティの左側）
  const int16_t dx = 55, dy = STANDBY_FLOOR_Y - 5;
  spr.fillCircle(dx - 8, dy, 5, 0x4208);
  spr.drawCircle(dx - 8, dy, 5, 0x2104);
  spr.fillCircle(dx + 8, dy, 5, 0x4208);
  spr.drawCircle(dx + 8, dy, 5, 0x2104);
  spr.fillRect(dx - 8, dy - 1, 16, 3, 0x8410);

  // サッカーボール（サティの右側）
  const int16_t bxp = 185, byp = STANDBY_FLOOR_Y - 6;
  spr.fillCircle(bxp, byp, 6, TFT_WHITE);
  spr.drawCircle(bxp, byp, 6, TFT_BLACK);
  spr.fillCircle(bxp, byp, 2, TFT_BLACK);
  spr.drawPixel(bxp - 4, byp - 2, TFT_BLACK);
  spr.drawPixel(bxp + 4, byp - 2, TFT_BLACK);
  spr.drawPixel(bxp - 3, byp + 3, TFT_BLACK);
  spr.drawPixel(bxp + 3, byp + 3, TFT_BLACK);

  int8_t  bounce = (animF & 1) ? -6 : 0;
  int16_t cx = 120, cy = (int16_t)(STANDBY_FLOOR_Y - 16 + bounce);
  drawPet(spr, cx, cy, animF, false, false);

  spr.fillCircle(cx + 14, cy - 14, 2, 0x07FF);  // 汗
  spr.drawFastHLine(cx - 20, STANDBY_FLOOR_Y + 3, 12, 0x8410);  // モーションライン
  spr.drawFastHLine(cx + 8,  STANDBY_FLOOR_Y + 3, 12, 0x8410);
}

void drawStandbySnack() {
  drawStandbyIndoorBg();

  int16_t plateX = 158, plateY = STANDBY_FLOOR_Y - 2;
  spr.fillEllipse(plateX, plateY, 12, 4, TFT_WHITE);
  spr.drawEllipse(plateX, plateY, 12, 4, 0xC618);
  // 3色だんご
  spr.fillCircle(plateX - 6, plateY - 5, 4, TFT_WHITE);
  spr.fillCircle(plateX,     plateY - 5, 4, 0xFB08);
  spr.fillCircle(plateX + 6, plateY - 5, 4, 0x07E0);
  spr.drawFastVLine(plateX - 6, plateY - 1, 4, 0xA514);

  // ジュース（だんごの横）
  const int16_t gx = plateX + 22, gw = 10, gh = 14;
  const int16_t gy = STANDBY_FLOOR_Y - gh;
  spr.fillRect(gx - gw / 2, gy, gw, gh, 0xFB20);
  spr.drawRect(gx - gw / 2, gy, gw, gh, 0x8000);
  spr.fillRect(gx - gw / 2, gy, gw, 3, 0xFFDF);
  spr.drawFastVLine(gx + 2, gy - 6, 6, TFT_WHITE);

  // ペット（口をパクパク）
  bool mouthOpen = (animF & 1);
  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, mouthOpen, false);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（17-18時抽選：洗濯物／掃除機／料理）
// -----------------------------------------------------------------------
void drawStandbyLaundry() {
  drawStandbyIndoorBg();

  // 洗濯機（右端）
  const int16_t wmW = 28, wmH = 30;
  const int16_t wmX = 205, wmY = STANDBY_FLOOR_Y - wmH;
  spr.fillRoundRect(wmX - wmW / 2, wmY, wmW, wmH, 3, 0xE7BD);
  spr.drawRoundRect(wmX - wmW / 2, wmY, wmW, wmH, 3, 0x8410);
  spr.fillRect(wmX - wmW / 2 + 3, wmY + 3, wmW - 6, 3, TFT_WHITE);
  spr.fillCircle(wmX, wmY + wmH / 2 + 3, 9, 0x4A69);
  spr.drawCircle(wmX, wmY + wmH / 2 + 3, 9, TFT_WHITE);
  spr.drawCircle(wmX, wmY + wmH / 2 + 3, 6, 0x738E);

  const int16_t bw = 40, bh = 14;
  const int16_t bx = 168, by = STANDBY_FLOOR_Y - bh;
  spr.fillRoundRect(bx - bw / 2, by, bw, bh, 3, 0xC980);
  spr.drawRoundRect(bx - bw / 2, by, bw, bh, 3, 0x8000);
  spr.fillRect(bx - bw / 2 + 3,  by - 6, 14, 7, 0x05FF);
  spr.fillRect(bx - bw / 2 + 19, by - 6, 14, 7, 0xFB08);

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

void drawStandbyVacuum() {
  drawStandbyIndoorBg();

  // 掃除道具（ほうき／モップ／バケツ、右端）
  const int16_t bx1 = 200;
  spr.drawLine(bx1, STANDBY_FLOOR_Y - 4, bx1 - 3, STANDBY_FLOOR_Y - 40, 0xA514);
  spr.fillTriangle(bx1 - 8, STANDBY_FLOOR_Y - 4, bx1 + 2, STANDBY_FLOOR_Y - 4, bx1 - 3, STANDBY_FLOOR_Y - 14, 0xFFE0);
  spr.drawTriangle(bx1 - 8, STANDBY_FLOOR_Y - 4, bx1 + 2, STANDBY_FLOOR_Y - 4, bx1 - 3, STANDBY_FLOOR_Y - 14, 0x8000);

  const int16_t mx1 = 215;
  spr.drawLine(mx1, STANDBY_FLOOR_Y - 6, mx1, STANDBY_FLOOR_Y - 40, 0xA514);
  spr.fillCircle(mx1, STANDBY_FLOOR_Y - 4, 6, TFT_WHITE);
  spr.drawCircle(mx1, STANDBY_FLOOR_Y - 4, 6, 0xC618);

  const int16_t kx1 = 230;
  spr.fillRect(kx1 - 7, STANDBY_FLOOR_Y - 12, 14, 12, 0x051F);
  spr.drawRect(kx1 - 7, STANDBY_FLOOR_Y - 12, 14, 12, 0x000B);
  spr.drawLine(kx1 - 6, STANDBY_FLOOR_Y - 12, kx1, STANDBY_FLOOR_Y - 18, 0x4208);
  spr.drawLine(kx1 + 6, STANDBY_FLOOR_Y - 12, kx1, STANDBY_FLOOR_Y - 18, 0x4208);

  const int16_t vx = 175, vy = STANDBY_FLOOR_Y;
  spr.fillRoundRect(vx - 6, vy - 16, 12, 16, 3, 0x39C7);
  spr.drawRoundRect(vx - 6, vy - 16, 12, 16, 3, 0x2104);
  spr.drawLine(vx, vy - 16, vx - 18, vy - 24, 0x8410);
  spr.fillCircle(vx - 20, vy - 24, 3, 0x4208);
  spr.fillRect(vx - 4, vy - 4, 8, 4, 0x2104);
  spr.drawPixel(vx - 22, vy - 28, 0xC618);
  spr.drawPixel(vx - 24, vy - 31, TFT_WHITE);

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

void drawStandbyCooking() {
  drawStandbyIndoorBg();

  // 壁にかけた調理器具（フライパン／ほうちょう／フライ返し）
  const int16_t railY = 15;
  spr.drawFastHLine(178, railY, 56, 0x8410);

  const int16_t panX = 188, panY = railY + 18;
  spr.drawFastVLine(panX, railY, 6, 0x4208);
  spr.fillCircle(panX, panY, 8, 0x738E);
  spr.drawCircle(panX, panY, 8, 0x2104);
  spr.drawLine(panX + 8, panY, panX + 16, panY + 2, 0x4208);

  const int16_t knifeX = 208, knifeY = railY + 18;
  spr.drawFastVLine(knifeX, railY, 6, 0x4208);
  spr.fillTriangle(knifeX - 2, knifeY - 8, knifeX + 6, knifeY - 4, knifeX - 2, knifeY, 0xCE79);
  spr.fillRect(knifeX - 5, knifeY - 2, 4, 8, 0x4208);

  const int16_t spatX = 226, spatY = railY + 18;
  spr.drawFastVLine(spatX, railY, 6, 0x4208);
  spr.fillRect(spatX - 4, spatY - 9, 8, 7, 0xC618);
  spr.fillRect(spatX - 1, spatY - 2, 2, 10, 0x4208);

  // 食材（カッティングボードの上）
  const int16_t boardX = 130, boardW = 26, boardH = 4;
  const int16_t boardY = STANDBY_FLOOR_Y - boardH;
  spr.fillRoundRect(boardX - boardW / 2, boardY, boardW, boardH, 1, 0xC9B2);
  spr.drawRoundRect(boardX - boardW / 2, boardY, boardW, boardH, 1, 0x8000);
  spr.fillCircle(boardX - 5, boardY - 3, 3, 0xF800);
  spr.fillRect(boardX + 1, boardY - 5, 4, 5, 0xFC60);
  spr.fillTriangle(boardX + 1, boardY - 5, boardX + 5, boardY - 5, boardX + 3, boardY - 8, 0x07E0);

  const int16_t px = 168, py = STANDBY_FLOOR_Y;
  spr.fillRect(px - 14, py - 5, 28, 5, 0x4208);
  spr.fillEllipse(px, py - 9, 14, 5, 0x39C7);
  spr.drawEllipse(px, py - 9, 14, 5, 0x2104);
  spr.fillRect(px - 12, py - 12, 24, 4, 0x8410);

  int8_t wob = (animF & 1) ? 1 : -1;
  spr.drawLine(px - 6, py - 15, px - 6 + wob, py - 23, 0xC618);
  spr.drawLine(px,     py - 15, px     + wob, py - 23, 0xC618);
  spr.drawLine(px + 6, py - 15, px + 6 + wob, py - 23, 0xC618);

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面（21-23時抽選：ヨガ／洗い物／アロマセラピー）
// -----------------------------------------------------------------------
void drawStandbyYoga() {
  drawStandbyIndoorBg();

  // バランスボール
  const int16_t ballX = 195, ballR = 14;
  const int16_t ballY = STANDBY_FLOOR_Y - ballR;
  spr.fillCircle(ballX, ballY, ballR, 0xF81F);
  spr.drawCircle(ballX, ballY, ballR, 0xA000);
  spr.drawEllipse(ballX - 4, ballY - 5, 5, 3, 0xFDDF);

  const int16_t mw = 50, mh = 6;
  const int16_t mx = 120 - mw / 2, my = STANDBY_FLOOR_Y - mh;
  spr.fillRoundRect(mx, my, mw, mh, 2, 0x9772);
  spr.drawRoundRect(mx, my, mw, mh, 2, 0x4010);

  int8_t stretch = (animF & 1) ? -3 : 0;
  drawPet(spr, 120, STANDBY_FLOOR_Y - 16 + stretch, animF, false, false);
}

void drawStandbyDishes() {
  drawStandbyIndoorBg();

  const int16_t sw = 36, sh = 10;
  const int16_t sx0 = 150, sy0 = STANDBY_FLOOR_Y - sh;

  // 蛇口と流れる水（animFで水量がゆれる）
  const int16_t faucetX = sx0 + sw / 2;
  spr.drawFastHLine(faucetX - 8, sy0 - 18, 9, 0x8410);
  spr.drawFastVLine(faucetX,     sy0 - 18, 8, 0x8410);
  spr.drawFastVLine(faucetX - 8, sy0 - 18, 6, 0x8410);
  int8_t flow = (animF & 1) ? 1 : 0;
  spr.drawFastVLine(faucetX - 8, sy0 - 12, 6 + flow, 0xBDF7);
  spr.drawFastVLine(faucetX - 7, sy0 - 12, 5 + flow, TFT_WHITE);

  // シンク
  spr.fillRoundRect(sx0, sy0, sw, sh, 2, 0xBDF7);
  spr.drawRoundRect(sx0, sy0, sw, sh, 2, 0x4208);
  spr.fillEllipse(sx0 + sw / 2 - 4, sy0 + 1, 6, 2, TFT_WHITE);  // お皿
  spr.fillCircle(sx0 + 6,  sy0 - 2, 2, TFT_WHITE);                // あわ
  spr.fillCircle(sx0 + 20, sy0 - 1, 2, TFT_WHITE);

  // あわつきスポンジ
  const int16_t spX = sx0 - 10, spY = sy0 - 1;
  spr.fillRoundRect(spX - 4, spY - 2, 8, 5, 1, 0xFFE0);
  spr.fillCircle(spX - 4, spY - 4, 2, TFT_WHITE);
  spr.fillCircle(spX,     spY - 5, 2, TFT_WHITE);
  spr.fillCircle(spX + 4, spY - 3, 2, TFT_WHITE);

  // 食器かご（右側）
  const int16_t rkX = 205, rkW = 30, rkH = 4;
  const int16_t rkY = STANDBY_FLOOR_Y - 18;
  spr.fillRect(rkX - rkW / 2, rkY + 14, rkW, rkH, 0x4A69);
  spr.drawRect(rkX - rkW / 2, rkY + 14, rkW, rkH, 0x2104);
  for (int i = 0; i < 3; i++) {
    int16_t rpx = rkX - rkW / 2 + 5 + i * 9;
    spr.fillRoundRect(rpx - 3, rkY, 6, 14, 1, TFT_WHITE);
    spr.drawRoundRect(rpx - 3, rkY, 6, 14, 1, 0xC618);
  }

  drawPet(spr, 90, STANDBY_FLOOR_Y - 16, animF, false, false);
}

void drawStandbyAroma() {
  drawStandbyIndoorBgPink();

  const int16_t ax = 168, ah = 10;
  const int16_t ay = STANDBY_FLOOR_Y - ah;
  spr.fillRoundRect(ax - 7, ay, 14, ah, 3, 0xC618);
  spr.drawRoundRect(ax - 7, ay, 14, ah, 3, 0x4208);
  spr.fillCircle(ax, ay - 1, 4, 0x4DFF);

  // 香りのエフェクト（ゆらゆらの2本＋ふわふわ漂う粒）
  const uint16_t C_SCENT = 0xFB9A;
  int8_t wob = (animF & 1) ? 1 : -1;
  spr.drawLine(ax, ay - 4,           ax + wob,     ay - 12, C_SCENT);
  spr.drawLine(ax + wob, ay - 12,    ax,            ay - 20, C_SCENT);
  spr.drawLine(ax - 6, ay - 6,       ax - 6 - wob,  ay - 14, C_SCENT);
  spr.drawLine(ax - 6 - wob, ay - 14, ax - 6,       ay - 22, C_SCENT);
  spr.fillCircle(ax + 8 + wob,  ay - 16, 1, C_SCENT);
  spr.fillCircle(ax - 10 - wob, ay - 24, 1, C_SCENT);
  spr.fillCircle(ax + 2,        ay - 26, 1, C_SCENT);

  // ペット（目を閉じてリラックス）
  const int16_t petX = 90, petY = STANDBY_FLOOR_Y - 16;
  drawPet(spr, petX, petY, animF, false, false);
  drawPetClosedEyes(petX, petY);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面ディスパッチ
// -----------------------------------------------------------------------
void drawStandbyScreen() {
  switch (standbyScene) {
    case STANDBY_BATH:     drawStandbyBath();    break;
    case STANDBY_SLEEP:    drawStandbySleep();   break;
    case STANDBY_SUNBATH:  drawStandbySunbath(); break;
    case STANDBY_MANGA:    drawStandbyManga();   break;
    case STANDBY_FLOWER:   drawStandbyFlower();  break;
    case STANDBY_NAP:      drawStandbyNap();     break;
    case STANDBY_EXERCISE: drawStandbyExercise();break;
    case STANDBY_SNACK:    drawStandbySnack();   break;
    case STANDBY_LAUNDRY:  drawStandbyLaundry(); break;
    case STANDBY_VACUUM:   drawStandbyVacuum();  break;
    case STANDBY_COOKING:  drawStandbyCooking(); break;
    case STANDBY_YOGA:     drawStandbyYoga();    break;
    case STANDBY_DISHES:   drawStandbyDishes();  break;
    case STANDBY_AROMA:    drawStandbyAroma();   break;
    default:                drawStandbyMeal(standbyScene == STANDBY_DINNER); break;
  }
}

