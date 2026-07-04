// たからものデータ：名前・説明・アイコン描画
// スポット順: [0]=もり [1]=うみべ [2]=へいげん [3]=まち [4]=やま [5]=こうえん [6]=ゆうえんち

const uint16_t TREASURE_COLORS[7] = {
  0xF800, 0xFC60, 0xFFE0, 0x07E0, 0x07FF, 0x001F, 0xF81F
};

// たからもの名 [spotIdx 0-6][tidx 0-6]
const char* TREASURE_NAMES[7][7] = {
  // [0] もり
  { "あかいキノコ", "うすーいはっぱ", "こうてつドングリ", "ちょうのはね", "まつぼっくり", "ひかるたけづつ", "こんじきのえだ" },
  // [1] うみべ
  { "しろいかいがら", "つやつやガラス", "ひすいのウロコ", "しましまウキワ", "まっさおサンゴ", "カニのこうら", "つやめくワカメ" },
  // [2] へいげん
  { "むぎほ", "ひまわりのたね", "ほしのかけら", "そらのしずく", "バラのはなびら", "くものカケラ", "さめたマグマ" },
  // [3] まち
  { "きんのコイン", "コルクせん", "キーホルダー", "ほしシール", "きらめくしおり", "ウルトラボール", "なくしたボタン" },
  // [4] やま
  { "ブルークリスタル", "エーデルワイス", "ゆきのけっしょう", "ゆらめくはね", "かせき", "たいこのやじり", "ひかりコケ" },
  // [5] こうえん
  { "よつばのクローバー", "タンポポのわたげ", "ねむるおうかん", "かざぐるま", "レアカード", "リボン", "どろだんご" },
  // [6] ゆうえんち
  { "チケットのはんけん", "カチューシャ", "まほうのステッキ", "きねんメダル", "かちぬきカップ", "ポップコーンバケット", "かいぞくのつるぎ" },
};

// たからもの説明 [spotIdx 0-6][tidx 0-6]
const char* TREASURE_DESCS[7][7] = {
  // [0] もり
  { "たべないほうがよさそう",
    "ペラッペラ。むこうが すけてみえる...",
    "なまりだま みたいだ",
    "おオレンジいろの りんぷん つき",
    "キングサイズの まつかさ！",
    "たけ そのものが ひかっている",
    "ズッシリと おもい。ほんものかも...？" },
  // [1] うみべ
  { "うみべでひろったかいがら",
    "ひのひかりをあびて キラキラかがやいている",
    "なんの さかな なんだろう？",
    "ながれついた エンジョイ",
    "うみのそこでそだった サンゴ",
    "しょっきに できちゃいそう",
    "ミネラルたっぷり！かも" },
  // [2] へいげん
  { "かぜにゆれていた むぎのほ",
    "かじってみたら いがいとおいしかった",
    "ながれぼしの いきつくさきに おちていた",
    "そらがとけたような まっさおな いし",
    "なぜか いつまでも かれない...",
    "ちぎれておちてきた しろいふわふわ",
    "ひえかたまった ようがん。あなだらけだ" },
  // [3] まち
  { "がいこくの おかねかな？",
    "なにかにつかえそうで なににもつかえない",
    "みかけても かわないかも...",
    "ほしのかたち。そのうえ プクプク！",
    "ラメいりのブックマーク",
    "3ばいはねるらしい。こわくて ためせない",
    "このボタンに にあうふくは もってない" },
  // [4] やま
  { "すきとおる いし。ひかりを あおくする",
    "ちょうじょうに さく しろいはな",
    "なぜか ずっと とけない...",
    "みてると ねむくなる うごきをしている",
    "おおむかしの いきものの かたち",
    "むかしのひとが ぶきにしていたのかも？",
    "ぼんやりと はっこうしている" },
  // [5] こうえん
  { "わりと みつけやすかった",
    "とんでいきそう。フーーー",
    "はっくつされた ビンのふた",
    "まわらなくても きれいだ",
    "きずだらけで かちは なさそう",
    "まっかないろが ひたすらに めだつ",
    "さいこうけっさく かも..." },
  // [6] ゆうえんち
  { "おもいでの かみきれ",
    "パークないの ドレスコード",
    "という なまえの オモチャだ",
    "げんていひん うったら たかくつくかも？",
    "しょうりの あかしだ",
    "あらって なんどでも つかいまわせる",
    "という たてまえの オモチャだ" },
};

// -----------------------------------------------------------------------
// たからものアイコン描画
//   cx,cy = 中心  r = 半径  spotIdx = マップ(0-6)  tidx = たからもの(0-6)
//   acquired = false → 黒塗り未入手表示
// -----------------------------------------------------------------------
void drawTreasureIcon(int16_t cx, int16_t cy, int16_t r,
                      int8_t spotIdx, int8_t tidx, bool acquired) {
  if (!acquired) {
    spr.fillCircle(cx, cy, r, 0x2104);
    spr.drawCircle(cx, cy, r, 0x4208);
    return;
  }

  int16_t s = max((int16_t)1, (int16_t)(r / 8));

  switch (spotIdx) {

    // ===== もり =====
    case 0:
      switch (tidx) {
        case 0: // きのこ
          spr.fillCircle(cx, cy - s, r * 3 / 4, 0xF800);
          spr.fillRect(cx - s * 2, cy, s * 4, r / 2 + s, 0xFFFF);
          spr.fillCircle(cx - s * 2, cy - s * 2, s, 0xFFFF);
          spr.fillCircle(cx + s * 2, cy - s * 2, s, 0xFFFF);
          break;
        case 1: // はっぱ
          spr.fillEllipse(cx, cy, r / 2, r * 3 / 4, 0x07E0);
          spr.drawLine(cx, cy - r * 3 / 4, cx, cy + r * 3 / 4, 0x0320);
          break;
        case 2: // どんぐり
          spr.fillCircle(cx, cy + s * 2, r * 2 / 3, 0xC508);
          spr.fillRoundRect(cx - r / 2, cy - r / 2, r, r / 3 + s, s, 0x8400);
          spr.drawFastVLine(cx, cy - r / 2 - s * 2, s * 2, 0x8400);
          break;
        case 3: // ちょうちょ
          spr.fillEllipse(cx - r / 2, cy - r / 3, r / 2, r * 2 / 3, 0xFB20);
          spr.fillEllipse(cx + r / 2, cy - r / 3, r / 2, r * 2 / 3, 0xFB20);
          spr.fillEllipse(cx - r / 3, cy + r / 3, r / 3, r / 2,     0xFD40);
          spr.fillEllipse(cx + r / 3, cy + r / 3, r / 3, r / 2,     0xFD40);
          spr.fillCircle(cx, cy, s * 2, 0x4208);
          break;
        case 4: // てんとうむし
          spr.fillCircle(cx, cy + s, r * 3 / 4, 0xF800);
          spr.drawFastVLine(cx, cy - r / 4, r, TFT_BLACK);
          spr.fillCircle(cx - r / 3, cy, s * 2, TFT_BLACK);
          spr.fillCircle(cx + r / 3, cy, s * 2, TFT_BLACK);
          spr.fillCircle(cx, cy - r / 4, r / 3, TFT_BLACK);
          break;
        case 5: // まつぼっくり
          spr.fillEllipse(cx, cy, r / 2, r * 3 / 4, 0xC508);
          spr.drawFastHLine(cx - r / 2, cy - r / 3, r, 0x6320);
          spr.drawFastHLine(cx - r / 2, cy,         r, 0x6320);
          spr.drawFastHLine(cx - r / 2, cy + r / 3, r, 0x6320);
          break;
        case 6: // うさぎのあし
          spr.fillEllipse(cx, cy + s * 2, r / 2, r * 2 / 3, 0xFFFF);
          spr.fillCircle(cx - r / 3, cy - r / 3, s * 2 + 1, 0xFFFF);
          spr.fillCircle(cx,         cy - r / 2, s * 2 + 1, 0xFFFF);
          spr.fillCircle(cx + r / 3, cy - r / 3, s * 2 + 1, 0xFFFF);
          break;
      }
      break;

    // ===== うみべ =====
    case 1:
      switch (tidx) {
        case 0: // かいがら
          spr.fillEllipse(cx, cy, r * 2 / 3, r * 3 / 4, 0xFFA0);
          spr.drawLine(cx, cy - r * 3 / 4, cx - r / 2, cy + r / 4, 0xC508);
          spr.drawLine(cx, cy - r * 3 / 4, cx,         cy + r * 3 / 4, 0xC508);
          spr.drawLine(cx, cy - r * 3 / 4, cx + r / 2, cy + r / 4, 0xC508);
          break;
        case 1: // ひとで
          spr.fillCircle(cx, cy, r / 4, 0xFBA0);
          spr.fillCircle(cx,              cy - r * 3 / 4, r / 4, 0xFBA0);
          spr.fillCircle(cx + r * 7 / 10, cy - r * 2 / 10, r / 4, 0xFBA0);
          spr.fillCircle(cx + r * 4 / 10, cy + r * 6 / 10, r / 4, 0xFBA0);
          spr.fillCircle(cx - r * 4 / 10, cy + r * 6 / 10, r / 4, 0xFBA0);
          spr.fillCircle(cx - r * 7 / 10, cy - r * 2 / 10, r / 4, 0xFBA0);
          spr.drawLine(cx, cy, cx,              cy - r * 3 / 4, 0xFBA0);
          spr.drawLine(cx, cy, cx + r * 7 / 10, cy - r * 2 / 10, 0xFBA0);
          spr.drawLine(cx, cy, cx + r * 4 / 10, cy + r * 6 / 10, 0xFBA0);
          spr.drawLine(cx, cy, cx - r * 4 / 10, cy + r * 6 / 10, 0xFBA0);
          spr.drawLine(cx, cy, cx - r * 7 / 10, cy - r * 2 / 10, 0xFBA0);
          break;
        case 2: // さかな
          spr.fillEllipse(cx - s, cy, r * 2 / 3, r / 2, 0x05FF);
          spr.fillTriangle(cx + r / 2, cy, cx + r, cy - r / 3, cx + r, cy + r / 3, 0x05FF);
          spr.fillCircle(cx - r / 3, cy - s, s + 1, TFT_BLACK);
          break;
        case 3: // うきわ
          spr.fillCircle(cx, cy, r, 0xF800);
          spr.fillCircle(cx, cy, r * 2 / 3, 0xFFFF);
          spr.fillRect(cx - s, cy - r, s * 2, r * 2, 0xFFFF);
          spr.fillRect(cx - r, cy - s, r * 2, s * 2, 0xFFFF);
          break;
        case 4: // さんご
          spr.drawFastVLine(cx, cy, r * 3 / 4, 0xF810);
          spr.drawLine(cx, cy - r / 4, cx - r / 2, cy - r, 0xF810);
          spr.drawLine(cx, cy - r / 4, cx + r / 2, cy - r, 0xF810);
          spr.drawLine(cx - r / 2, cy - r, cx - r * 3 / 4, cy - r * 5 / 4, 0xF810);
          spr.drawLine(cx - r / 2, cy - r, cx - r / 4,     cy - r * 5 / 4, 0xF810);
          spr.drawLine(cx + r / 2, cy - r, cx + r / 4,     cy - r * 5 / 4, 0xF810);
          spr.drawLine(cx + r / 2, cy - r, cx + r * 3 / 4, cy - r * 5 / 4, 0xF810);
          break;
        case 5: // ガラスびん
          spr.fillRoundRect(cx - r / 3,     cy - r / 4,     r * 2 / 3, r * 3 / 4 + s, s, 0x867D);
          spr.fillRoundRect(cx - r / 5,     cy - r * 3 / 4, r * 2 / 5, r / 2, s, 0x867D);
          spr.fillRect(cx - r / 5, cy - r / 4 - s, r * 2 / 5, s * 2, 0x2945);
          break;
        case 6: // ちいさなかに
          spr.fillEllipse(cx, cy, r / 2, r / 3, 0xFB08);
          spr.fillTriangle(cx - r / 2, cy, cx - r, cy - r / 3, cx - r / 2, cy + r / 3, 0xFB08);
          spr.fillTriangle(cx + r / 2, cy, cx + r, cy - r / 3, cx + r / 2, cy + r / 3, 0xFB08);
          spr.drawFastHLine(cx - r / 4, cy + r / 3, s * 3, 0xFB08);
          spr.drawFastHLine(cx + r / 4 - s * 3, cy + r / 3, s * 3, 0xFB08);
          break;
      }
      break;

    // ===== へいげん =====
    case 2:
      switch (tidx) {
        case 0: // むぎのほ
          spr.drawFastVLine(cx, cy - r, r * 2, 0x8400);
          for (int i = -3; i <= 3; i++) {
            if (i == 0) continue;
            int16_t ey = cy + i * r / 4;
            spr.fillEllipse(cx + (i > 0 ? r / 3 : -r / 3), ey, r / 4, r / 6, 0xFFE0);
          }
          break;
        case 1: // ひまわりのたね
          spr.fillEllipse(cx, cy, r / 3, r * 2 / 3, 0x8420);
          spr.drawFastVLine(cx, cy - r * 2 / 3, r * 4 / 3, 0xC618);
          break;
        case 2: // バッタ
          spr.fillEllipse(cx + s * 2, cy, r * 2 / 3, r / 3, 0x07E0);
          spr.fillCircle(cx - r / 3, cy, r / 4, 0x07E0);
          spr.drawLine(cx + r / 3, cy + r / 4, cx + r, cy + r * 3 / 4, 0x0400);
          spr.drawLine(cx + r / 3, cy + r / 4, cx + r, cy - r / 4, 0x0400);
          break;
        case 3: // そらのいし
          spr.fillRoundRect(cx - r / 2, cy - r / 2, r, r, s * 2, 0x8C71);
          spr.fillCircle(cx - r / 4, cy - r / 4, r / 4, 0xAD75);
          break;
        case 4: // かぜのはね
          spr.fillEllipse(cx, cy, r / 4, r, 0xFFFF);
          spr.drawLine(cx, cy - r, cx - r / 2, cy + r, 0xC618);
          spr.drawFastHLine(cx - r / 3, cy - r / 3, r * 2 / 3, 0xC618);
          spr.drawFastHLine(cx - r / 3, cy,         r * 2 / 3, 0xC618);
          spr.drawFastHLine(cx - r / 3, cy + r / 3, r * 2 / 3, 0xC618);
          break;
        case 5: // くものかけら
          spr.fillCircle(cx - r / 3, cy, r / 2, 0xE71C);
          spr.fillCircle(cx + r / 3, cy, r / 2, 0xE71C);
          spr.fillCircle(cx, cy - r / 4, r / 2, 0xFFFF);
          spr.fillRect(cx - r / 2, cy, r, r / 2, 0xFFFF);
          break;
        case 6: // つちのたま
          spr.fillCircle(cx, cy, r * 3 / 4, 0x8400);
          spr.fillCircle(cx - r / 4, cy - r / 4, r / 5, 0xA520);
          spr.fillCircle(cx + r / 4, cy + r / 6, r / 6, 0x6300);
          break;
      }
      break;

    // ===== まち =====
    case 3:
      switch (tidx) {
        case 0: // きんのコイン
          spr.fillCircle(cx, cy, r * 3 / 4, 0xFFE0);
          spr.drawCircle(cx, cy, r * 3 / 4, 0xC500);
          spr.drawLine(cx - r / 4, cy - r / 3, cx, cy, 0xC500);
          spr.drawLine(cx + r / 4, cy - r / 3, cx, cy, 0xC500);
          spr.drawFastVLine(cx, cy, r / 3, 0xC500);
          spr.drawFastHLine(cx - r / 4, cy + r / 6, r / 2, 0xC500);
          break;
        case 1: // チケット
          spr.fillRoundRect(cx - r * 3 / 4, cy - r / 3, r * 3 / 2, r * 2 / 3, s, 0xFFFF);
          spr.fillRect(cx - r * 3 / 4, cy - r / 3, r / 5, r * 2 / 3, 0xFB08);
          spr.drawFastVLine(cx - r / 4, cy - r / 3, r * 2 / 3, 0xC618);
          for (int y2 = cy - r / 3; y2 < cy + r / 3; y2 += s * 3)
            spr.drawPixel(cx - r / 4, y2, 0x000F);
          break;
        case 2: // キーホルダー
          spr.drawCircle(cx - r / 3, cy - r / 4, r / 2, 0xC618);
          spr.drawCircle(cx - r / 3, cy - r / 4, r / 2 - s, 0xFFE0);
          spr.fillRect(cx + r / 6, cy + r / 6, r / 2, r / 3, 0xC618);
          spr.drawLine(cx, cy, cx + r / 6, cy + r / 6 + r / 6, 0xC618);
          break;
        case 3: // ほしシール
          spr.fillTriangle(cx, cy - r * 4 / 5, cx - r / 2, cy + r / 2, cx + r / 2, cy + r / 2, 0xFD20);
          spr.fillTriangle(cx, cy + r * 4 / 5, cx - r / 2, cy - r / 2, cx + r / 2, cy - r / 2, 0xFD20);
          break;
        case 4: // しおり
          spr.fillRoundRect(cx - r / 3, cy - r, r * 2 / 3, r * 2, s, 0x05FF);
          spr.fillTriangle(cx - r / 3, cy + r, cx, cy + r / 2, cx + r / 3, cy + r, 0x000F);
          break;
        case 5: // ガムボール
          spr.fillCircle(cx, cy, r * 3 / 4, 0xF81F);
          spr.fillCircle(cx - r / 4, cy - r / 4, r / 4, 0xFF9F);
          break;
        case 6: // ボタン
          spr.fillCircle(cx, cy, r * 3 / 4, 0xAD75);
          spr.drawCircle(cx, cy, r * 3 / 4, 0x528A);
          spr.fillCircle(cx - r / 4, cy - r / 4, s * 2, 0x528A);
          spr.fillCircle(cx + r / 4, cy - r / 4, s * 2, 0x528A);
          spr.fillCircle(cx - r / 4, cy + r / 4, s * 2, 0x528A);
          spr.fillCircle(cx + r / 4, cy + r / 4, s * 2, 0x528A);
          break;
      }
      break;

    // ===== やま =====
    case 4:
      switch (tidx) {
        case 0: // クリスタル
          spr.fillTriangle(cx, cy - r, cx - r / 2, cy, cx + r / 2, cy, 0x867D);
          spr.fillTriangle(cx - r / 2, cy, cx + r / 2, cy, cx, cy + r * 2 / 3, 0xAEFC);
          spr.drawTriangle(cx, cy - r, cx - r / 2, cy, cx + r / 2, cy, TFT_WHITE);
          break;
        case 1: // エーデルワイス
          spr.fillCircle(cx,              cy - r / 2,      r / 3, 0xFFFF);
          spr.fillCircle(cx - r * 7 / 16, cy - r / 4,     r / 3, 0xFFFF);
          spr.fillCircle(cx - r * 7 / 16, cy + r / 4,     r / 3, 0xFFFF);
          spr.fillCircle(cx,              cy + r / 2,      r / 3, 0xFFFF);
          spr.fillCircle(cx + r * 7 / 16, cy + r / 4,     r / 3, 0xFFFF);
          spr.fillCircle(cx + r * 7 / 16, cy - r / 4,     r / 3, 0xFFFF);
          spr.fillCircle(cx, cy, r / 4, 0xFFE0);
          break;
        case 2: // ゆきのけっしょう
          spr.drawFastHLine(cx - r, cy, r * 2, 0xC6FF);
          spr.drawLine(cx - r * 7 / 8, cy - r / 2, cx + r * 7 / 8, cy + r / 2, 0xC6FF);
          spr.drawLine(cx - r * 7 / 8, cy + r / 2, cx + r * 7 / 8, cy - r / 2, 0xC6FF);
          spr.fillCircle(cx, cy, s * 2, 0xC6FF);
          break;
        case 3: // わしのはね
          spr.fillEllipse(cx + s * 2, cy, r / 3, r, 0xAD55);
          spr.drawLine(cx, cy - r, cx + s * 3, cy + r, 0x8410);
          for (int i = -2; i <= 2; i++)
            spr.drawFastHLine(cx, cy + i * r / 3, r / 2, 0x6B23);
          break;
        case 4: // かせき（アンモナイト）
          spr.drawCircle(cx, cy, r * 3 / 4, 0xC508);
          spr.drawCircle(cx, cy, r / 2,     0xC508);
          spr.drawCircle(cx, cy, r / 4,     0xC508);
          spr.drawLine(cx, cy, cx, cy - r * 3 / 4, 0xC508);
          break;
        case 5: // やじり
          spr.fillTriangle(cx, cy - r, cx - r / 2, cy + r / 2, cx + r / 2, cy + r / 2, 0x8410);
          spr.fillTriangle(cx - r / 4, cy + r / 3, cx - r / 2, cy + r / 2,
                           cx, cy + r / 3, 0x000F);
          spr.fillTriangle(cx + r / 4, cy + r / 3, cx + r / 2, cy + r / 2,
                           cx, cy + r / 3, 0x000F);
          break;
        case 6: // ほうせき
          spr.fillTriangle(cx, cy - r * 2 / 3, cx - r / 2, cy, cx + r / 2, cy, 0x07FF);
          spr.fillTriangle(cx - r / 2, cy, cx, cy + r * 2 / 3, cx + r / 2, cy, 0x05DF);
          spr.drawTriangle(cx, cy - r * 2 / 3, cx - r / 2, cy, cx + r / 2, cy, TFT_WHITE);
          spr.drawTriangle(cx - r / 2, cy, cx, cy + r * 2 / 3, cx + r / 2, cy, TFT_WHITE);
          break;
      }
      break;

    // ===== こうえん =====
    case 5:
      switch (tidx) {
        case 0: // よつばのクローバー
          spr.fillCircle(cx - r / 3, cy - r / 3, r / 2, 0x07E0);
          spr.fillCircle(cx + r / 3, cy - r / 3, r / 2, 0x07E0);
          spr.fillCircle(cx - r / 3, cy + r / 3, r / 2, 0x07E0);
          spr.fillCircle(cx + r / 3, cy + r / 3, r / 2, 0x07E0);
          spr.drawFastVLine(cx, cy, r * 3 / 4, 0x0400);
          break;
        case 1: // タンポポのわたげ
          spr.fillCircle(cx, cy, r / 4, 0xFFE0);
          { const int8_t tx[8] = {0,7,10,7,0,-7,-10,-7};
            const int8_t ty[8] = {-10,-7,0,7,10,7,0,-7};
            for (int a = 0; a < 8; a++) {
              int16_t ex = cx + (int16_t)(r * tx[a] / 10);
              int16_t ey = cy + (int16_t)(r * ty[a] / 10);
              spr.drawLine(cx, cy, ex, ey, 0xC618);
              spr.fillCircle(ex, ey, s, 0xFFFF);
            }
          }
          break;
        case 2: // トンボ
          spr.fillEllipse(cx, cy, s * 2, r * 3 / 4, 0x05FF);
          spr.fillEllipse(cx - r / 2, cy - r / 3, r / 2, r / 4, 0xC6FF);
          spr.fillEllipse(cx + r / 2, cy - r / 3, r / 2, r / 4, 0xC6FF);
          spr.fillEllipse(cx - r / 2, cy + r / 3, r / 2, r / 4, 0xC6FF);
          spr.fillEllipse(cx + r / 2, cy + r / 3, r / 2, r / 4, 0xC6FF);
          break;
        case 3: // かざぐるま
          spr.fillTriangle(cx, cy - s,     cx - r * 3/4, cy - r, cx - r * 3/4, cy - s,  0xF800);
          spr.fillTriangle(cx, cy + s,     cx + r * 3/4, cy + r, cx + r * 3/4, cy + s,  0x07E0);
          spr.fillTriangle(cx - s, cy,     cx - r, cy + r * 3/4, cx - s, cy + r * 3/4,  0xFFE0);
          spr.fillTriangle(cx + s, cy,     cx + r, cy - r * 3/4, cx + s, cy - r * 3/4,  0x001F);
          spr.fillCircle(cx, cy, s * 2, 0xC618);
          break;
        case 4: // ふうせん
          spr.fillCircle(cx, cy - r / 4, r * 2 / 3, 0xFB08);
          spr.fillTriangle(cx - s, cy + r / 4, cx + s, cy + r / 4, cx, cy + r / 4 + s * 2, 0xFB08);
          spr.drawLine(cx, cy + r / 4 + s * 2, cx - r / 4, cy + r, 0xC618);
          break;
        case 5: // リボン
          spr.fillTriangle(cx - s, cy, cx - r, cy - r / 2, cx - r, cy + r / 2, 0xF81F);
          spr.fillTriangle(cx + s, cy, cx + r, cy - r / 2, cx + r, cy + r / 2, 0xF81F);
          spr.fillCircle(cx, cy, r / 4, 0xFD20);
          break;
        case 6: // まるいいし
          spr.fillCircle(cx, cy, r * 3 / 4, 0x8410);
          spr.fillCircle(cx - r / 4, cy - r / 4, r / 4, 0xA534);
          break;
      }
      break;

    // ===== ゆうえんち =====
    case 6:
      switch (tidx) {
        case 0: // のりものふだ
          spr.fillRoundRect(cx - r * 2/3, cy - r / 2, r * 4/3, r, s * 2, 0xFFE0);
          spr.drawRoundRect(cx - r * 2/3, cy - r / 2, r * 4/3, r, s * 2, 0xC500);
          spr.fillCircle(cx - r / 2, cy, s * 2, 0xF800);
          spr.fillCircle(cx + r / 2, cy, s * 2, 0x07E0);
          break;
        case 1: // まるいふうせん
          spr.fillCircle(cx, cy - s * 2, r * 3 / 4, 0xF81F);
          spr.fillCircle(cx - r / 4, cy - s * 4, r / 4, 0xFF9F);
          spr.fillTriangle(cx - s, cy + r / 4, cx + s, cy + r / 4,
                           cx, cy + r / 4 + s * 2, 0xF81F);
          spr.drawLine(cx, cy + r / 4 + s * 2, cx + r / 4, cy + r, 0xC618);
          break;
        case 2: // わたあめ
          spr.fillCircle(cx - r / 4, cy - r / 4, r / 2, 0xFD7F);
          spr.fillCircle(cx + r / 4, cy - r / 4, r / 2, 0xFF9F);
          spr.fillCircle(cx, cy,     r / 2, 0xFB1F);
          spr.drawFastVLine(cx, cy + r / 4, r * 3 / 4, 0xC508);
          break;
        case 3: // きねんメダル
          spr.fillRect(cx - s * 3, cy - r / 2, s * 3, r / 4 + s * 2, 0xFB08);
          spr.fillRect(cx,         cy - r / 2, s * 3, r / 4 + s * 2, 0xFB08);
          spr.fillCircle(cx, cy + s * 4, r * 2 / 3, 0xFFE0);
          spr.drawCircle(cx, cy + s * 4, r * 2 / 3, 0xC500);
          break;
        case 4: // かちぬきカップ
          spr.fillTriangle(cx - r * 2/3, cy - r / 2,
                           cx + r * 2/3, cy - r / 2, cx, cy + r / 2, 0xFFE0);
          spr.fillRect(cx - r / 4, cy + r / 2, r / 2, r / 4, 0xC500);
          spr.fillRect(cx - r / 2, cy + r * 3/4, r, s * 2, 0xC500);
          break;
        case 5: // ポップコーン
          spr.fillRect(cx - r / 2, cy, r, r * 3 / 4, 0xFD20);
          spr.drawRect(cx - r / 2, cy, r, r * 3 / 4, 0xC500);
          spr.fillCircle(cx - r / 3, cy - r / 3, r / 3, 0xFFFF);
          spr.fillCircle(cx + r / 3, cy - r / 3, r / 3, 0xFFE0);
          spr.fillCircle(cx, cy - r / 2, r / 3, 0xFFA0);
          break;
        case 6: // りんごあめ
          spr.fillCircle(cx, cy - s * 2, r * 2 / 3, 0xF800);
          spr.fillTriangle(cx - s, cy - r * 2/3, cx + s, cy - r * 2/3,
                           cx, cy - r, 0x07E0);
          spr.drawFastVLine(cx, cy + r / 4, r * 3 / 4, 0xC508);
          break;
      }
      break;
  }
}
