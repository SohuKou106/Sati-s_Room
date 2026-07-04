// 朝刊システム（見出し・描画）
// NUM_HEADLINES / NEWS_BONUS_START / NEWS_BONUS_COUNT は day27.ino で定義

const char* NEWS_HEADLINES[NUM_HEADLINES] = {
  "キャベツが大豊作！値下がり中",
  "近所の猫が3日ぶりに無事帰宅",
  "新型そーだマシン発売、即完売",
  "公園のベンチがリニューアル",
  "謎の雲の正体はシャボン玉だった",
  "商店街でスタンプラリー開催",
  "今年の花粉は去年より2割多い",
  "駅前に新しいパン屋が開店",
  "今夜は流れ星が見ごろです",
  "近所の犬がドッグショー優勝",
  "テスト中にパン作る 教師逮捕",
  "遊園地 最大260分待ちの大行列",
  "枯れない花が見つかる 世界初",
  "世界一大きいジャガイモ サイズ更新",
  "伝説のパスタのレシピ 一般公開",
  "オークション「アトラスの涙」8億で落札",
  "お花型UFO 世界各地で確認される",
  "取引マン ビジネスの秘訣に迫る",
  "脱走したカンガルー 住宅街の真ん中で捕獲",
  "新型ゲーム機抽選開始 倍率200倍",
  "遊園地リニューアル！アトラクションがパワーアップ",
  "商店街と遊園地のコラボイベント 今日から開催",
  "遊園地公式キャラクター「ニャッホ」くんの誕生日 イベント開催中"
};
// 上記3つ（末尾, idx20-22）は抽選時にフィーバーチケット3枚ボーナスの特別見出し
// （NEWS_BONUS_START/NEWS_BONUS_COUNT は day27.ino で定義、結合順の都合上こちらでは使わない）

// 封筒アイコン付き通知バブル（bx,by = 左上座標）
void drawNewsBubble(int16_t bx, int16_t by) {
  const int16_t BW = 16, BH = 12;
  spr.fillRoundRect(bx, by, BW, BH, 2, TFT_WHITE);
  spr.drawRoundRect(bx, by, BW, BH, 2, TFT_BLACK);
  spr.fillTriangle(bx + 4, by + BH - 1, bx + 9, by + BH - 1, bx + 6, by + BH + 5, TFT_WHITE);
  spr.drawLine(bx + 4, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  spr.drawLine(bx + 9, by + BH - 1, bx + 6, by + BH + 5, TFT_BLACK);
  spr.drawRect(bx + 2, by + 2, BW - 4, BH - 4, TFT_BLACK);
  spr.drawLine(bx + 2,      by + 2, bx + BW / 2, by + BH / 2 - 1, TFT_BLACK);
  spr.drawLine(bx + BW - 3, by + 2, bx + BW / 2, by + BH / 2 - 1, TFT_BLACK);
}

// ボーナス見出し演出（フィーバーチケット×3 てにいれた！きらめくバナー）
void drawNewsBonusBanner(uint32_t now) {
  const int16_t BX = 16, BY = 88, BW = 208, BH = 40;
  uint16_t bg = ((now / 150) & 1) ? (uint16_t)0xFEA0 : (uint16_t)0xFFE0;  // 金色がきらめく

  spr.fillRoundRect(BX, BY, BW, BH, 5, bg);
  spr.drawRoundRect(BX,     BY,     BW,     BH,     5, TFT_WHITE);
  spr.drawRoundRect(BX + 1, BY + 1, BW - 2, BH - 2, 4, 0xFB20);

  // 4隅にきらめき
  uint16_t sparkC = ((now / 150) & 1) ? (uint16_t)TFT_WHITE : (uint16_t)0xFFE0;
  spr.fillCircle(BX - 3,      BY + 4,      2, sparkC);
  spr.fillCircle(BX + BW + 3, BY + 4,      2, sparkC);
  spr.fillCircle(BX - 3,      BY + BH - 4, 2, sparkC);
  spr.fillCircle(BX + BW + 3, BY + BH - 4, 2, sparkC);

  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(0xF800, bg);
  const char* line1 = "ボーナスニュース！";
  spr.drawString(line1, BX + (BW - (int16_t)spr.textWidth(line1)) / 2, BY + 3);

  spr.setTextColor(TFT_BLACK, bg);
  const char* line2 = "フィーバーチケット×3 てにいれた！";
  spr.drawString(line2, BX + (BW - (int16_t)spr.textWidth(line2)) / 2, BY + 20);
}

// 通常見出し演出（フィーバーチケット×1 てにいれた！控えめな一行バナー）
void drawNewsNormalTicketBanner() {
  spr.setFont(&fonts::efontJA_12);
  const char* line = "フィーバーチケットを てにいれた！";
  int16_t bw = (int16_t)spr.textWidth(line) + 12;
  int16_t bh = 18;
  int16_t bx = (W - bw) / 2;
  int16_t by = 96;

  spr.fillRect(bx, by, bw, bh, TFT_WHITE);
  spr.drawRect(bx, by, bw, bh, TFT_BLACK);
  spr.setTextColor(TFT_BLACK, TFT_WHITE);
  spr.drawString(line, bx + 6, by + 3);
}

void drawNewspaperScreen(uint32_t now) {
  auto dt = M5.Rtc.getDateTime();

  // オーバーレイ領域（上半分）
  const int16_t OX = 3, OY = 2, OW = 220, OH = 66;
  // 吹き出し三角：ポスト中央(x=170)に向かって伸びる
  const int16_t TL = 163, TR = 177, TX = 170;
  const int16_t TYB = OY + OH - 1;  // オーバーレイ底辺のY
  const int16_t TYT = 79;           // 三角の先端（ポスト上端）

  // 1. 白地・三角を塗りつぶし
  spr.fillRoundRect(OX, OY, OW, OH, 3, TFT_WHITE);
  spr.fillTriangle(TL, TYB, TR, TYB, TX, TYT, TFT_WHITE);
  // 2. 枠線
  spr.drawRoundRect(OX, OY, OW, OH, 3, TFT_BLACK);
  // 3. 三角底辺部分の枠線を白で消して吹き出しにする
  spr.drawFastHLine(TL, TYB, TR - TL + 1, TFT_WHITE);
  // 4. 三角の斜辺
  spr.drawLine(TL, TYB, TX, TYT, TFT_BLACK);
  spr.drawLine(TR, TYB, TX, TYT, TFT_BLACK);

  // ヘッダー（黒帯）
  spr.fillRect(OX + 1, OY + 1, OW - 2, 16, TFT_BLACK);
  spr.setFont(&fonts::efontJA_12);
  spr.setTextColor(TFT_WHITE, TFT_BLACK);
  const char* ttl = "朝　刊";
  spr.drawString(ttl, OX + (OW - (int16_t)spr.textWidth(ttl)) / 2, OY + 2);

  // 日付
  char dateBuf[24];
  snprintf(dateBuf, sizeof(dateBuf), "%d年%d月%d日",
           (int)dt.date.year, (int)dt.date.month, (int)dt.date.date);
  spr.setTextColor(TFT_BLACK, TFT_WHITE);
  spr.drawString(dateBuf, OX + 5, OY + 20);

  // 区切り線
  spr.drawFastHLine(OX + 4, OY + 34, OW - 8, TFT_BLACK);

  // 見出し（幅に収まらなければ中点で2行に折り返す）
  const char* hl = NEWS_HEADLINES[newsHeadlineIdx];
  int16_t maxW = OW - 12;
  int16_t hlW  = (int16_t)spr.textWidth(hl);

  if (hlW <= maxW) {
    spr.drawString(hl, OX + 5, OY + 38);
  } else {
    int total = 0;
    for (int i = 0; hl[i]; ) {
      uint8_t b = (uint8_t)hl[i];
      i += (b >= 0xE0) ? 3 : (b >= 0xC0) ? 2 : 1;
      total++;
    }
    int half = total / 2, chars = 0, split = 0;
    for (int i = 0; hl[i] && chars < half; ) {
      uint8_t b = (uint8_t)hl[i];
      int step = (b >= 0xE0) ? 3 : (b >= 0xC0) ? 2 : 1;
      split += step; i += step; chars++;
    }
    char l1[64], l2[64];
    strncpy(l1, hl, split);       l1[split] = '\0';
    strncpy(l2, hl + split, 63);  l2[63]    = '\0';
    spr.drawString(l1, OX + 5, OY + 38);
    spr.drawString(l2, OX + 5, OY + 52);
  }

  if (now < newsTicketMsgEnd) {
    if (newsTicketBonus) drawNewsBonusBanner(now);
    else                 drawNewsNormalTicketBanner();
  }
}
