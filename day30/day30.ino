// Day 22 - おはなシュート（横スクロールシューティングミニゲーム追加）
// BtnA: 部屋表示中しゃべる / メニュー表示中は決定/アクション
// BtnB短押し: メニューを開く / メニュー表示中はタブ切替
// BtnB長押し: メニューを閉じてホームへ / ゲーム中はキャンセル
// M5StickC Plus / 横持ち 240x135（たんさんゲーム中は縦持ち 135x240）

#include <M5Unified.h>
#include <Preferences.h>

#define W       240
#define H       135
#define MENU_H   14
#define TW     135
#define TH_V   240

// ゲーム順: 0=コインあつめ, 1=たんさん, 2=しゅうかく, 3=おはなシュート
const int16_t TROPHY_BRONZE_THR[4] = { 20, 30, 20, 30 };
const int16_t TROPHY_SILVER_THR[4] = { 25, 35, 25, 40 };
const int16_t TROPHY_GOLD_THR[4]   = { 30, 40, 30, 50 };
// フィーバーモード専用トロフィー基準
const int16_t TROPHY_BRONZE_THR_FEVER[4] = { 300, 400, 160, 110 };
const int16_t TROPHY_SILVER_THR_FEVER[4] = { 330, 410, 165, 120 };
const int16_t TROPHY_GOLD_THR_FEVER[4]   = { 350, 420, 170, 130 };

#define BW_L  65
#define BW_R  175
#define BW_T  18
#define BW_B  85
#define MOVE_X1  85
#define MOVE_X2  165
#define MOVE_Y1  93
#define MOVE_Y2  110

// ===== さんぽイベント設定 =====
#define SANPO_EVENT_CHANCE  33   // イベント発生率(%)
#define EV_MASH_SECS         5   // 連打イベント時間(s)
#define EV_SEED_SECS         7   // たねふり/おかねふりイベント時間(s)
#define EV_SEED_NUT_MAX      5   // たねふりナット最大数
#define EV_FRUIT_SECS        5   // フルーツゲットチャンス時間(s)
#define EV_URCHIN_SECS       6   // ウニがふってきた時間(s)
#define EV_URCHIN_MAX        3   // 同時ウニ最大数

// イベント種別ID（マップごとに発生するイベントを切り替える）
#define EV_BRANCH         1   // みちがわかれている（全マップ共通）
#define EV_MASH           2   // おかねがうまってる
#define EV_SEEDRAIN        3   // たねがふってきた
#define EV_VEG_SHOP       4   // 野菜直売所だ！（もり）
#define EV_FRUIT_GAME     5   // フルーツゲットチャンス！（もり）
#define EV_MUSHROOM_SHOP  6   // きのこやさんだ！（へいげん）
#define EV_URCHIN          7   // ウニがふってきた！（うみべ）
#define EV_TRADER_Q       8   // 取引マンと出会った！（まち）
#define EV_MONEY_RAIN     9   // おかねがふってきた！（まち/ゆうえんち）
#define EV_HARVEST_GOD   10   // 豊作の神に出会った！（やま）
#define EV_FRUIT_SHOP    11   // フルーツやさんだ！（こうえん）
#define EV_CREPE_SHOP    12   // クレープが売ってる！（ゆうえんち）
#define EV_FEVER_TICKET  13   // フィーバーチケットをひろった！（まち/こうえん/ゆうえんち）
#define EV_INEKARI       14   // いねかり！（へいげん）

// ===== おまもり =====
#define OMAMORI_KINUN_PRICE   1500  // 金運：コイン1.5倍
#define OMAMORI_HOUSAKU_PRICE 3000  // 豊作：水やり効果2倍
#define OMAMORI_TABI_PRICE    10000 // たび：イベント発生率2倍
#define OMAMORI_SHIAWASE_PRICE 35000 // しあわせ：たからもの確率2倍

// ===== 取引マン =====
struct TradeOffer {
  int8_t  fruitIdx;    // 1st ingredient
  uint8_t fruitCost;   // 1st ingredient count
  int8_t  fruit2Idx;   // 2nd ingredient (-1=none)
  uint8_t fruit2Cost;  // 2nd ingredient count (0 if none)
  int8_t  rewardType;  // 0=ぼうし 1=からだ 2=スプレー
  int8_t  rewardIdx;
};
const TradeOffer TRADE_OFFERS[15] = {
  { 4, 10, -1, 0, 0, 4 },  // むぎ×10 → たびがさ
  { 2, 10, -1, 0, 1, 4 },  // きのこ×10 → ひょうたん
  { 0, 10, -1, 0, 0, 5 },  // トマト×10 → トマトぼうし
  { 1, 10, -1, 0, 0, 6 },  // にんじん×10 → にんじんぼうし
  { 3, 10, -1, 0, 0, 7 },  // わかめ×10 → わかめかんむり
  { 5, 10, -1, 0, 0, 8 },  // ハーブ×10 → ハーブかんむり
  { 6, 10, -1, 0, 1, 5 },  // ブルーベリー×10 → ブルーベリーネック
  { 7, 10, -1, 0, 1, 6 },  // いちご×10 → いちごブローチ
  { 8, 10, -1, 0, 1, 7 },  // さくらんぼ×10 → さくらんぼペンダント
  { 6,  5,  4, 5, 2, 5 },  // ブルーベリー×5+むぎ×5 → みずいろスプレー
  { 7,  5,  4, 5, 2, 6 },  // いちご×5+むぎ×5 → ピンクスプレー
  { 3,  5,  6, 5, 2, 7 },  // わかめ×5+ブルーベリー×5 → グレースプレー
  { 7, 10,  8,10, 2, 8 },  // いちご×10+さくらんぼ×10 → ラブリースプレー
  { 2, 10,  3,10, 2, 9 },  // きのこ×10+わかめ×10 → パンダスプレー
  { 8, 10,  5,10, 2,10 },  // さくらんぼ×10+ハーブ×10 → クリスマススプレー
};
int8_t currentTradeOffers[2] = {0, 1};

// 野菜買取マン価格: seed 0-1=おみせ購入可(x=¥50), 2-8=マップ専用(2x=¥100)
// はたけのみのり: seed 0-1由来=¥50, 2-8由来=¥150
const int16_t SEED_SELL_PRICE[9]  = {  10,  10, 20, 20, 20, 20, 20, 20, 20 };
const int16_t FRUIT_SELL_PRICE[9] = {  50,  50, 150, 150, 150, 150, 150, 150, 150 };

M5Canvas spr(&M5.Display);

// ===== アプリモード =====
enum AppMode : uint8_t {
  MODE_HOME, MODE_GAME, MODE_SELECT, MODE_SETTINGS, MODE_SETTINGS_IDLE,
  MODE_STORAGE, MODE_STORAGE_IDLE, MODE_SHOP, MODE_SHOP_IDLE, MODE_SHOP_TOP, MODE_SHOP_SUB,
  MODE_KIGAE, MODE_KIGAE_IDLE, MODE_KIGAE_COLOR, MODE_KIGAE_HAT, MODE_KIGAE_BODY,
  MODE_SETUP, MODE_SANPO_IDLE, MODE_SANPO, MODE_SANPO_PREP, MODE_SANPO_MAP,
  MODE_ZUKAN, MODE_ZUKAN_IDLE, MODE_ZUKAN_TREASURE, MODE_ZUKAN_MAP, MODE_ZUKAN_DETAIL,
  MODE_ZUKAN_SEED, MODE_ZUKAN_FRUIT,
  MODE_ZUKAN_KIGAE, MODE_ZUKAN_KIGAE_LIST,
  MODE_ZUKAN_FURN, MODE_ZUKAN_FURN_LIST, MODE_ZUKAN_TROPHY,
  MODE_DOOR_IDLE, MODE_OUTSIDE, MODE_OUTSIDE_DOOR, MODE_OUTSIDE_POST,
  MODE_NEWSPAPER, MODE_OUTSIDE_HATA, MODE_SEED_SELECT, MODE_HATA_EIYOU,
  MODE_STORAGE_SEED, MODE_STORAGE_FRUIT,
  // Day18: さんぽイベント
  MODE_SANPO_EVENT_ALERT,   // ！表示（1.5s）
  MODE_SANPO_EVENT_CHOICE,  // 分岐選択
  MODE_SANPO_EVENT_MASH,    // 連打おかね
  MODE_SANPO_EVENT_SEED,    // たねふり
  MODE_SANPO_EVENT_RESULT,  // イベントリザルト
  // Day19: おまもり
  MODE_KIGAE_OMAMORI,
  // Day20: 取引マン・野菜買取マン
  MODE_OUTSIDE_TRADER,  // 取引マン選択中
  MODE_TRADE,           // 取引画面
  MODE_OUTSIDE_BUYER,   // 野菜買取マン選択中
  MODE_BUYOUT,          // 買取画面
  // Day23: 家具カスタマイズ
  MODE_FURN_IDLE,       // かぐタブ（通常部屋表示、ハイライトなし）
  MODE_FURN_CAT,        // カテゴリ選択（部屋＋全枠ハイライト、BtnBでカテゴリ移動）
  MODE_FURN,            // 家具バリアント選択画面（フル画面）
  // Day24: マップ別さんぽイベント
  MODE_SANPO_EVENT_SHOP,       // 汎用ショップ（野菜直売所/きのこやさん/フルーツやさん/クレープ）
  MODE_SANPO_EVENT_FRUITGAME,  // フルーツゲットチャンス（コインあつめ式）
  MODE_SANPO_EVENT_URCHIN,     // ウニがふってきた（回避ゲーム）
  MODE_SANPO_EVENT_TRADERQ,    // 取引マンと出会った（とりひき/あいさつ選択）
  MODE_SANPO_EVENT_TRADE2,     // 取引マンと出会った（取引実行）
  // Day25: 待ち受け画面
  MODE_STANDBY,                // 起動時の時刻別待ち受け画面
  // Day27: いねかり（へいげん）
  MODE_SANPO_EVENT_INEKARI,    // いねかり！（準備待ち→スライド評価）
  // Day29: 節分（2/3）の鬼
  MODE_OUTSIDE_ONI,            // 鬼選択中
  // Day30: ？？？ひみつスポットのエンディング演出
  MODE_SECRET_ENDING,
  MODE_SECRET_CAVE             // 2回目以降：洞窟内を自由に動き回る（出口/宝箱を選択）
};
AppMode appMode = MODE_HOME;

// ===== ゲームリスト =====
const char* GAME_NAMES[] = { "コインあつめ", "たんさん", "しゅうかく", "おはなシュート" };
const int   NUM_GAMES    = sizeof(GAME_NAMES) / sizeof(GAME_NAMES[0]);
int8_t      selectCursor = 0;

// ===== ペット状態 =====
enum PetMode : uint8_t { WANDERING, IDLING };
PetMode  petMode     = WANDERING;
uint32_t tModeEnd    = 0;
float    petFX       = 125.0f, petFY = 102.0f;
int16_t  targetX     = 125,    targetY = 102;
uint32_t tPickTarget = 0;
uint8_t  animF       = 0;
uint32_t tLastAnim   = 0;

// ===== スピーチ =====
const char* SPEECHES[] = {
  "オハヨー",   "プンゲプンゲ", "ゴハン マダ？",
  "コンニチハ", "イオナズン",   "ゲンキゲンキ",
  "ニャーー",   "ネヨウカナ",   "wow",
  "イイテンキ", "アツクナイ？", "コリャー",
  "ガンバルゾ", "ネムーーイ",   "オヤスミー",
  "コーヒー ノム？", "ハワイアーン", "トレビアーン",
  "シュワシュワ", "ノド カワイタ", "モウカッタ",
  "ドクショ ナウ", "オモチー", "ウナウナギ",
  "サンポッポ", "オタカラ！", "ビタミンシー",
  "ザ・ハッスル", "カンキ シヨウ", "ナンダコレ",
  "マモマモ", "バトル", "グミ タベル？",
  "トリヒキニク", "カーリングー", "アッタカイ",
  "ヤッホー", "ヤッタネ", "ナンデヤネン",
  "キウイ", "モウエエデショ", "ホオズキー",
  "モョモョー", "アカルイネ", "ヤッタルデ",
  "アトチョット", "キラキラー", "ヤマノテセン"
};
const int NUM_SPEECHES = sizeof(SPEECHES) / sizeof(SPEECHES[0]);
const char* currentSpeech = nullptr;
uint32_t    speechEnd = 0;

// ===== 設定 =====
uint8_t volLevel      = 0;
uint8_t brightLevel   = 1;
int8_t  settingsCursor = 0;
bool    resetConfirm  = false;

// ===== ブザー =====
struct BeepNote { uint16_t freq; uint16_t dur; };
const BeepNote BEEP_SPEECH[]   = { {880,  60}, {1320,  60} };
const BeepNote BEEP_CATCH[]    = { {1320, 40}, {1760,  80} };
const BeepNote BEEP_MISS[]     = { {300,  80} };
const BeepNote BEEP_GAMEOVER[] = { {440, 150}, {330,  200} };
const BeepNote BEEP_SELECT[]   = { {1000, 35} };
const BeepNote BEEP_MOVE[]     = { {900,  25} };
const BeepNote BEEP_WARN[]     = { {660,  80} };
const BeepNote BEEP_WARN_HI[]  = { {990, 130} };
const BeepNote BEEP_OPEN[]     = { {880, 50}, {1100, 50}, {1320, 80}, {1760, 150} };
const BeepNote BEEP_SHAKE[]    = { {1200, 15} };
const BeepNote BEEP_TREASURE[] = { {880,60},{1100,60},{1320,60},{1760,80},{1320,40},{1760,60},{2200,200} };
const BeepNote* beepSeq    = nullptr;
int             beepSeqLen = 0;
int             beepIdx    = -1;
uint32_t        beepEnd    = 0;

#define BUZZ_PIN 2
void buzzOn(uint16_t freq) {
  if (volLevel == 2) return;
  ledcWriteTone(BUZZ_PIN, freq);
  if (volLevel == 1) ledcWrite(BUZZ_PIN, 32);
}
void buzzOff()             { ledcWriteTone(BUZZ_PIN, 0); }
void beepNext(uint32_t now) {
  beepIdx++;
  if (!beepSeq || beepIdx >= beepSeqLen) { buzzOff(); beepIdx = -1; return; }
  buzzOn(beepSeq[beepIdx].freq);
  beepEnd = now + beepSeq[beepIdx].dur;
}
void beepPlay(const BeepNote* seq, int len, uint32_t now) {
  beepSeq = seq; beepSeqLen = len; beepIdx = -1; beepNext(now);
}

// ===== コイン集めゲーム =====
#define GAME_SECS       15
#define COIN_LIFE     2000
#define RESULT_LOCK_MS 1500
const int16_t LANE_X[4]  = { 30, 90, 150, 210 };
const int16_t PLAYER_Y   = 105;
const int16_t COIN_Y_MIN = MENU_H + 25;
const int16_t COIN_Y_MAX = PLAYER_Y - 50;

// ===== さんぽ =====
#define SANPO_COST        40
#define SANPO_POWER_MAX  300
#define SANPO_DURATION  3500
#define SANPO_RESULT_MS 2200
#define TREASURE_CHANCE   10
#define SEED_CHANCE       25

int16_t  sanpoPower     = 0;
uint32_t sanpoEndMs     = 0;
int16_t  sanpoWalkX     = -20;
int32_t  sanpoReward    = 0;
uint32_t sanpoResultEnd = 0;
uint32_t tLastPowerUp   = 0;
int32_t  savedPwrAbsMin = -1;
bool     sanpoGotSeed   = false;
uint8_t  sanpoSeedType  = 0;

// ===== さんぽイベント =====
bool     sanpoEventTriggered = false;   // 今回の歩行でロール済み
uint8_t  sanpoEventType      = 0;       // 1=分岐 2=連打 3=たねふり
uint32_t sanpoEventAlertEnd  = 0;
uint32_t sanpoTimeRemain     = 0;       // イベント中断時の残り歩行時間

int8_t   evChoiceCursor      = 0;       // 0=ひだり 1=みぎ

uint32_t evMashEnd           = 0;
int16_t  evMashCount         = 0;

uint32_t evSeedEnd           = 0;
int16_t  evSeedScore         = 0;
float    evSeedPlayerX       = 120.0f;
struct EvSeedNut { float x, y, speed; bool active; bool golden; };
EvSeedNut evSeedNuts[EV_SEED_NUT_MAX];

uint32_t evResultEnd         = 0;
char     evResultText[64]    = "";
uint16_t evResultColor       = TFT_WHITE;

bool     evSeedIsMoney       = false;  // true: たねふり画面を「おかねふり」として解決

// 汎用ショップイベント（野菜直売所/きのこやさん/フルーツやさん/クレープ）
struct EvShopItem { int8_t seedType; int32_t price; };  // seedType: 0-8=種, -1=さんぽパワー
const EvShopItem EV_SHOP_VEG[3]      = { { 0, 100 }, { 1, 100 }, { 5, 150 } };  // トマト/にんじん/ハーブ
const EvShopItem EV_SHOP_MUSHROOM[1] = { { 2, 150 } };                           // きのこ
const EvShopItem EV_SHOP_FRUIT[3]    = { { 7, 150 }, { 8, 150 }, { 6, 150 } };  // いちご/さくらんぼ/ブルーベリー
const EvShopItem EV_SHOP_CREPE[1]    = { { -1, 300 } };                          // さんぽパワー+100
const EvShopItem* evShopItems        = EV_SHOP_VEG;
const char*       evShopTitle        = "";
int8_t            evShopCount        = 0;
int8_t            evShopCursor       = 0;

// フルーツゲットチャンス（コインあつめ式ミニゲーム）
int8_t   evFruitPlayerPos = 0;
int8_t   evFruitLane      = 0;
int16_t  evFruitY         = 0;
uint32_t evFruitExpire    = 0;
bool     evFruitVisible   = false;
int16_t  evFruitScore     = 0;
uint32_t evFruitEnd       = 0;

// ウニがふってきた（しゅうかくの逆・回避ゲーム）
struct EvFallObj { float x, y, speed; bool active; };
EvFallObj evUrchins[EV_URCHIN_MAX];
float    evUrchinPlayerX  = 120.0f;
uint32_t evUrchinEndMs    = 0;
uint32_t evUrchinNextTick = 0;
bool     evUrchinHitFlag  = false;
int16_t  evUrchinReward   = 0;

// いねかり（へいげん限定）: 準備待ち→横スライド評価
#define EV_INEKARI_SLIDE_MS 2000
uint8_t  inekariPhase    = 0;   // 0=じゅんび待ち（A待ち） 1=スライド評価中
uint32_t inekariSlideEnd = 0;
float    inekariSumAY    = 0;
float    inekariSumAX    = 0;
float    inekariSumAZ    = 0;
uint16_t inekariFrames    = 0;

// 取引マンと出会った
int8_t  evTraderChoiceCursor = 0;       // 0=とりひきする 1=あいさつする
int8_t  evTradeOffers[2]     = { 0, 1 };
int8_t  evTradeCursor        = 0;

// 豊作の神に出会った（次のしゅうかく量2倍）
bool harvestBonusActive = false;

// ===== Day25: 待ち受け画面 =====
#define STANDBY_LUNCH     1   // 12時：ごはん
#define STANDBY_DINNER    2   // 19時：晩ごはん
#define STANDBY_BATH      3   // 20時：おふろ
#define STANDBY_SLEEP     4   // 1～8時：ねている（フラグ管理なし・毎回表示）
// 9-11/13-16/17-18/21-23時：1時間に1回抽選で表示（候補にハズレ＝なし を含む）
#define STANDBY_SUNBATH   5   // 9-11時: 外で日向ぼっこ
#define STANDBY_MANGA     6   // 9-11時: マンガを読む
#define STANDBY_FLOWER    7   // 9-11時: 植木鉢の花を見る
#define STANDBY_NAP       8   // 13-16時: 昼寝
#define STANDBY_EXERCISE  9   // 13-16時: 運動
#define STANDBY_SNACK    10   // 13-16時: おやつ
#define STANDBY_LAUNDRY  11   // 17-18時: 洗濯物をたたむ
#define STANDBY_VACUUM   12   // 17-18時: 掃除機をかける
#define STANDBY_COOKING  13   // 17-18時: 料理
#define STANDBY_YOGA     14   // 21-23時: ヨガ
#define STANDBY_DISHES   15   // 21-23時: 洗い物
#define STANDBY_AROMA    16   // 21-23時: アロマセラピー

uint8_t standbyScene  = 0;       // 0=表示なし
bool    sbLunchShown  = false;
bool    sbDinnerShown = false;
bool    sbBathShown   = false;
uint8_t sbFlagDay     = 0;       // フラグが有効な日（変わったらリセット）

// 抽選制の待ち受け画面（4ブロック：候補3種＋「なし」を1時間に1回抽選）
struct StandbyBlock { uint8_t hourLo, hourHi; uint8_t scenes[3]; };
const StandbyBlock STANDBY_BLOCKS[4] = {
  {  9, 11, { STANDBY_SUNBATH, STANDBY_MANGA,    STANDBY_FLOWER  } },
  { 13, 16, { STANDBY_NAP,     STANDBY_EXERCISE, STANDBY_SNACK   } },
  { 17, 18, { STANDBY_LAUNDRY, STANDBY_VACUUM,   STANDBY_COOKING } },
  { 21, 23, { STANDBY_YOGA,    STANDBY_DISHES,   STANDBY_AROMA   } },
};
uint8_t sbBlockUsed[4]     = { 0, 0, 0, 0 };       // bit0-2:候補1-3使用済み bit3:「なし」使用済み
uint8_t sbBlockLastHour[4] = { 255, 255, 255, 255 }; // 255=未抽選

// デバッグコマンド用：シーン名↔ID対応表
struct StandbyDebugCmd { const char* name; uint8_t scene; };
const StandbyDebugCmd STANDBY_DEBUG_CMDS[] = {
  { "STANDBYLUNCH",    STANDBY_LUNCH    },
  { "STANDBYDINNER",   STANDBY_DINNER   },
  { "STANDBYBATH",     STANDBY_BATH     },
  { "STANDBYSLEEP",    STANDBY_SLEEP    },
  { "STANDBYSUNBATH",  STANDBY_SUNBATH  },
  { "STANDBYMANGA",    STANDBY_MANGA    },
  { "STANDBYFLOWER",   STANDBY_FLOWER   },
  { "STANDBYNAP",      STANDBY_NAP      },
  { "STANDBYEXERCISE", STANDBY_EXERCISE },
  { "STANDBYSNACK",    STANDBY_SNACK    },
  { "STANDBYLAUNDRY",  STANDBY_LAUNDRY  },
  { "STANDBYVACUUM",   STANDBY_VACUUM   },
  { "STANDBYCOOKING",  STANDBY_COOKING  },
  { "STANDBYYOGA",     STANDBY_YOGA     },
  { "STANDBYDISHES",   STANDBY_DISHES   },
  { "STANDBYAROMA",    STANDBY_AROMA    },
};
#define NUM_STANDBY_DEBUG_CMDS (sizeof(STANDBY_DEBUG_CMDS) / sizeof(STANDBY_DEBUG_CMDS[0]))

// ===== さんぽマップ =====
#define NUM_SANPO_SPOTS 7

const int8_t MAP_SEED_IDX[NUM_SANPO_SPOTS] = { 2, 3, 4, 5, 6, 7, 8 };

struct SanpoSpot {
  const char* name;
  int16_t     mapX, mapY;
  uint16_t    groundColor;
  uint16_t    roadColor;
};
const SanpoSpot SANPO_SPOTS[NUM_SANPO_SPOTS] = {
  { "もり",       120,  62, 0x0340, 0x6B23 },
  { "うみべ",     155,  88, 0xF6E0, 0x055F },
  { "へいげん",   194,  48, 0x8580, 0xC508 },
  { "まち",       113,  28, 0x7BEF, 0x39C7 },
  { "やま",       160,  32, 0x5140, 0xB5B6 },
  { "こうえん",    45,  36, 0x0560, 0x8A45 },
  { "ゆうえんち",  62,  90, 0xF81F, 0xFFE0 },
};
int8_t  sanpoSpotIdx        = 0;
bool    sanpoSecretSelected = false;  // Day30: ずかんコンプリートで現れる「？？？」スポットを選択中か
uint8_t treasureBits[NUM_SANPO_SPOTS] = {};

// ===== Day30: ？？？ひみつスポットのエンディング演出 =====
uint8_t  secretPhase      = 0;      // 0=暗闇を歩く 1=！ 2=洞窟が明るくなる 3=ジャンプして喜ぶ 4=クリア画面
uint32_t secretPhaseStart = 0;      // 現在のフェーズが始まったmillis()（drawSecretEndingScreen内の経過時間計算用）
uint32_t secretPhaseEnd   = 0;
bool     secretEndingSeen = false;  // 一度エンディングを見たか（NVS保存。trueなら2回目以降の洞窟フリーローム演出）
uint8_t  secretCaveFocus  = 0;      // MODE_SECRET_CAVEでのカーソル位置（0=出口 1=宝箱）
bool     secretReturnToCave = false; // クリア画面終了後にMODE_SECRET_CAVEへ戻すか（falseならMODE_HOMEへ）
bool    sanpoGotTreasure = false;
bool    mapUnlocked[NUM_SANPO_SPOTS] = {};

// マップ別イベントテーブル（分岐EV_BRANCHは全マップ共通で別途加わる）
const uint8_t SPOT_EVENT_COUNT[NUM_SANPO_SPOTS] = { 3, 2, 3, 3, 2, 3, 3 };
const uint8_t SPOT_EVENTS[NUM_SANPO_SPOTS][3] = {
  { EV_SEEDRAIN,   EV_VEG_SHOP,      EV_FRUIT_GAME    },  // 0 もり
  { EV_MASH,       EV_URCHIN,        0                },  // 1 うみべ
  { EV_MASH,       EV_MUSHROOM_SHOP, EV_INEKARI       },  // 2 へいげん
  { EV_TRADER_Q,   EV_MONEY_RAIN,    EV_FEVER_TICKET  },  // 3 まち
  { EV_SEEDRAIN,   EV_HARVEST_GOD,   0                },  // 4 やま
  { EV_MASH,       EV_FRUIT_SHOP,    EV_FEVER_TICKET  },  // 5 こうえん
  { EV_MONEY_RAIN, EV_CREPE_SHOP,    EV_FEVER_TICKET  },  // 6 ゆうえんち
};

// マップに応じたイベント種別をランダムに1つ選ぶ（分岐も含めて等確率）
uint8_t pickSanpoEventType(int8_t spotIdx) {
  int n    = (int)SPOT_EVENT_COUNT[spotIdx] + 1;  // +1 = 分岐
  int pick = (int)random(n);
  return (pick == 0) ? (uint8_t)EV_BRANCH : SPOT_EVENTS[spotIdx][pick - 1];
}

// ===== RTC・初回セットアップ =====
uint8_t  currentHour   = 12;
uint8_t  currentMin    = 0;
uint8_t  currentDay    = 1;
uint8_t  currentMonth  = 1;
uint32_t tLastRtcRead  = 0;
bool     rtcSetDone    = false;

// ===== 季節イベント（Day29）=====
#define FW_MAX 5   // 花火の同時発火スロット数（8月の夜、複数同時に上がるようにするための小さなプール）
uint32_t fwNextMs          = 0;             // 次の花火発射を試みる時刻
uint32_t fwStartMs[FW_MAX] = {};            // 0=このスロットは非発火中
int16_t  fwX[FW_MAX] = {}, fwY[FW_MAX] = {};
uint16_t fwColor[FW_MAX]   = {};
uint32_t santaNextMs    = 0;   // 次のサンタ出現時刻（12/24の夜）
uint32_t santaStartMs   = 0;   // 0=非表示中
int8_t   debugSeasonMonth     = -1;  // デバッグ強制: -1=無効
int8_t   debugSeasonDay       = -1;
bool     debugSeasonForceNight = false;
bool     debugSeasonForceDay   = false;
bool     seasonSnowToday   = false;   // 12月（24日以外）の今日が雪の日かどうか（日替わり抽選）
bool     seasonSakuraToday = false;   // 4月の今日が桜の日かどうか（日替わり抽選）
bool     seasonRainToday   = false;   // 6月の今日が雨の日かどうか（日替わり抽選）
uint8_t  seasonFlagMonth   = 0xFF;    // 上記3フラグを最後に判定した月日（日替わり検出用）
uint8_t  seasonFlagDay     = 0xFF;

// 月日が変わったら season*Today を日替わりで抽選し直す（35%の確率で発生）
void updateSeasonDailyFlags() {
  if (seasonFlagMonth == currentMonth && seasonFlagDay == currentDay) return;
  seasonFlagMonth = currentMonth;
  seasonFlagDay   = currentDay;
  seasonSnowToday   = (currentMonth == 12 && currentDay != 24 && random(100) < 35);
  seasonSakuraToday = (currentMonth == 4  && random(100) < 35);
  seasonRainToday   = (currentMonth == 6  && random(100) < 35);
}

// 今日が2/3（節分）かどうか。デバッグコマンド SEASONSETSUBUN にも対応
bool isSetsubunDayNow() {
  uint8_t effMonth = (debugSeasonMonth >= 0) ? (uint8_t)debugSeasonMonth : currentMonth;
  uint8_t effDay   = (debugSeasonDay   >= 0) ? (uint8_t)debugSeasonDay   : currentDay;
  return effMonth == 2 && effDay == 3;
}

// 今日が1/1（元旦）かどうか。デバッグコマンド SEASONNEWYEAR にも対応
bool isNewYearsDayNow() {
  uint8_t effMonth = (debugSeasonMonth >= 0) ? (uint8_t)debugSeasonMonth : currentMonth;
  uint8_t effDay   = (debugSeasonDay   >= 0) ? (uint8_t)debugSeasonDay   : currentDay;
  return effMonth == 1 && effDay == 1;
}

// 今日が5/5（こどもの日）かどうか。デバッグコマンド SEASONKODOMO にも対応
bool isChildrensDayNow() {
  uint8_t effMonth = (debugSeasonMonth >= 0) ? (uint8_t)debugSeasonMonth : currentMonth;
  uint8_t effDay   = (debugSeasonDay   >= 0) ? (uint8_t)debugSeasonDay   : currentDay;
  return effMonth == 5 && effDay == 5;
}

// 今日が3/3（桃の節句・ひなまつり）かどうか。デバッグコマンド SEASONHINA にも対応
bool isHinaMatsuriDayNow() {
  uint8_t effMonth = (debugSeasonMonth >= 0) ? (uint8_t)debugSeasonMonth : currentMonth;
  uint8_t effDay   = (debugSeasonDay   >= 0) ? (uint8_t)debugSeasonDay   : currentDay;
  return effMonth == 3 && effDay == 3;
}

// ===== 節分の鬼（Day29）=====
const char* oniSpeech    = nullptr;  // 鬼の吹き出し（currentSpeechとは別管理。ペットと違い鬼自身が喋るため）
uint32_t    oniSpeechEnd = 0;
uint16_t    oniRewardYear  = 0;      // 最後にツノを渡した年月日（同じ節分の日に2回目以降は「ガオー」だけにする）
uint8_t     oniRewardMonth = 0;
uint8_t     oniRewardDay   = 0;

// ===== 朝刊・畑 =====
#define NUM_HEADLINES 23
#define NEWS_BONUS_START 20   // この見出し以降(idx20-22)はフィーバーチケット3枚ボーナス
#define NEWS_BONUS_COUNT 3
extern const char* NEWS_HEADLINES[];  // day27_news.ino より前にコンパイルされるため前方宣言
#define NUM_SEEDS 9
bool     newsUnread      = false;
uint8_t  newsDay         = 0;
uint8_t  newsHeadlineIdx = 0;
uint32_t newsTicketMsgEnd = 0;  // フィーバーチケット獲得演出の表示終了時刻（非永続）
bool     newsTicketBonus  = false;  // true=ボーナス見出し(x3・豪華) false=通常(x1・控えめ)
uint8_t  setupStep     = 0;
uint16_t setupYear     = 2025;
uint8_t  setupMonth    = 1;
uint8_t  setupDay      = 1;
uint8_t  setupHour     = 12;
uint8_t  setupMin      = 0;

// ===== 畑状態 =====
uint8_t  farmState      = 0;
uint8_t  farmSeedType   = 0;
uint16_t farmPlantYear  = 0;
uint8_t  farmPlantMonth = 0;
uint8_t  farmPlantDay   = 0;
uint8_t  farmPlantHour  = 0;
uint8_t  farmFruits[NUM_SEEDS] = {};
uint8_t  seedStock[NUM_SEEDS]  = {};
bool     seedEverGot[NUM_SEEDS]  = {};   // ずかん用：一度でも手に入れたか（在庫が0になっても消えない）
bool     fruitEverGot[NUM_SEEDS] = {};
int8_t   seedSelectIdx  = 0;
int8_t   seedSelectScroll   = 0;
int8_t   storageCategoryCursor = 0;

bool     gameRunning = false;
bool     gameOver    = false;
int16_t  gameScore   = 0;
int16_t  highScore   = 0;
int16_t  highScoreFever = 0;
int16_t  coinFeverStreak = 0;
uint32_t gameEndMs   = 0;
uint32_t gameOverMs  = 0;
int8_t   playerPos   = 0;
int8_t   coinLane    = 0;
int16_t  coinY       = 0;
uint32_t coinExpire  = 0;
bool     coinVisible = false;
int8_t   activeGame  = 0;
bool     isVertical  = false;
bool     menuVisible = false;
bool     isOutside   = false;

// ===== Serial =====
String serialBuf = "";

// ===== しゅうかくゲーム =====
#define HARVEST_SECS      30
#define HARVEST_NUT_MAX    8
#define HARVEST_CATCH_W   22
#define HARVEST_PLAYER_Y 104
#define HARVEST_GROUND_Y 120

struct HarvestNut {
  float x, y, speed;
  bool  active;
  bool  golden;
  bool  urchin;
};
HarvestNut harvestNuts[HARVEST_NUT_MAX];
float      harvestPlayerX  = 120.0f;
int16_t    harvestHighScore = 0;
int16_t    harvestHighScoreFever = 0;

// ===== おはなシュート =====
#define OHANA_BULLET_MAX   60
#define OHANA_ENEMY_MAX    14
#define OHANA_EBULLET_MAX  12
#define OHANA_ITEM_MAX     10

enum OhanaPhase : uint8_t { OHANA_IDLE, OHANA_PLAY, OHANA_BOSS, OHANA_RESULT };
OhanaPhase ohanaPhase = OHANA_IDLE;

struct OhanaBullet  { float x, y; bool active; };
struct OhanaEnemy   { float x, y, targetX, vx, vy; bool active; uint8_t type; int8_t hp; uint32_t lastShot; };
struct OhanaEBullet { float x, y, vx, vy; bool active; };
struct OhanaItem    { float x, y; bool active; uint8_t type; };

OhanaBullet   ohanaBullets[OHANA_BULLET_MAX];
OhanaEnemy    ohanaEnemies[OHANA_ENEMY_MAX];
OhanaEBullet  ohanaEBullets[OHANA_EBULLET_MAX];
OhanaItem     ohanaItems[OHANA_ITEM_MAX];

float    ohanaPlayerX    = 30.0f;
float    ohanaPlayerY    = 67.0f;
int8_t   ohanaLives      = 3;
int16_t  ohanaScore      = 0;
int16_t  ohanaHighScore  = 0;
int16_t  ohanaHighScoreFever = 0;
bool     ohanaBombUsed   = false;
uint32_t ohanaEndMs      = 0;
uint32_t ohanaLastShot   = 0;
uint32_t ohanaNextSpawn  = 0;
uint32_t ohanaInvincEnd  = 0;

uint8_t  ohanaPowerRapid = 0;     // 連射アイテム取得数（増えるほど発射間隔短縮）
uint8_t  ohanaPowerBig   = 0;     // ショットサイズ段階（0〜3）
uint8_t  ohanaPowerRows  = 1;

bool     ohanaBossAlive    = false;
float    ohanaBossX        = 220.0f;
float    ohanaBossY        = 67.0f;
float    ohanaBossVY       = 1.5f;
int32_t  ohanaBossHp       = 0;  // startOhana()でOHANA_BOSS_HPに設定される
int32_t  ohanaBossMaxHp    = 0;  // startOhana()でOHANA_BOSS_HP(フィーバー時は3倍)に設定される
uint32_t ohanaBossLastShot = 0;

// ===== たんさんゲーム =====
enum TansanPhase : uint8_t { TANSAN_IDLE, TANSAN_COUNTDOWN, TANSAN_SHAKE, TANSAN_OPENING, TANSAN_RESULT };
TansanPhase tansanPhase      = TANSAN_IDLE;
int16_t  tansanShakeCount    = 0;
int16_t  tansanButtonCount   = 0;  // フィーバー限定: BtnA押下回数（スコア計算に使う）
int16_t  tansanHighScore     = 0;
int16_t  tansanHighScoreFever = 0;
uint32_t tansanPhaseEnd      = 0;
bool     warned3 = false, warned2 = false, warned1 = false;
bool     shakeRising         = false;
uint32_t shakeDebounceMs     = 0;

// ===== 進捗・トロフィー =====
#define WALLET_MAX 999999
int32_t wallet             = 0;
bool    trophyBronze[4]    = {};
bool    trophySilver[4]    = {};
bool    trophyGold[4]      = {};
bool    trophyBronzeFever[4] = {};
bool    trophySilverFever[4] = {};
bool    trophyGoldFever[4]   = {};
uint8_t newTrophyEarned    = 0;
bool    feverMode          = false;
int16_t feverTickets       = 0;  // フィーバーモードのプレイ券（ミニゲーム開始ごとに1枚消費）
bool     feverUnlocked        = false;  // 通常モード全4ゲームで金トロフィーを取るとtrueに
bool     feverUnlockMsgPending = false; // アンロック直後、ゲーム選択画面で1回だけ通知するためのフラグ
uint32_t feverUnlockMsgEnd     = 0;     // 通知オーバーレイの表示終了時刻（millis基準）

// ===== ショップ・きがえ =====
#define SPRAY_PRICE      120
#define SEED_PRICE       100
#define MAP_PRICE        1500
#define HAT_PRICE        300
#define BODY_ACC_PRICE   300
#define NUM_SHOP_ITEMS    70
#define NUM_FURN_CAT       9
#define NUM_FURN_VAR_MAX   7
const uint8_t  FURN_NUM_VARS[9]    = { 6, 6, 6, 6, 7, 6, 7, 6, 6 };
const int32_t FURN_SHOP_PRICES[47] = {
   500, 1000,  600,  700,  900,        // ライト    v1-v5
   500,  800,  600,  600, 2000,        // ドア      v1-v5
   400,  400,  600,  500,  500,        // ラグ      v1-v5
   600,  800,  700, 1200,  700,        // サッシ    v1-v5
   500,  800,  500,  800,  900,  900,  // 時計      v1-v6
  1000, 1200,  700,  800, 1500,        // その他    v1-v5
   600,  400, 1500,  900,  500, 1200,  // かべかけ  v1-v6
   500,  700, 1200,  700,  900,        // 床        v1-v5
   500,  700,  600,  500,  900,        // かべがみ  v1-v5
};
const int8_t MAP_SHOP_SPOT[4]   = { 3, 4, 5, 6 };
const char*  MAP_SHOP_NAMES[4]  = { "まちのちず", "やまのちず", "こうえんのちず", "ゆうえんちのちず" };

const uint16_t SPRAY_COLORS[]    = { 0xFB08, 0x05FF, 0xFEA0, 0x9772, 0xCD5B,
                                      0x867D, 0xFB9A, 0xC618, 0xF81F, 0xFFFF, 0x0400 };
const char*    SPRAY_NAMES[]     = { "あか", "あお", "きいろ", "みどり", "むらさき",
                                      "みずいろ", "ピンク", "グレー", "ラブリー", "パンダ", "クリスマス" };
const uint16_t PET_BODY_COLORS[] = { 0xFFFF, 0xFB08, 0x05FF, 0xFEA0, 0x9772, 0xCD5B,
                                      0x867D, 0xFB9A, 0xC618, 0xF81F, 0xFFFF, 0x0400 };
const uint16_t PET_EAR_COLORS[]  = { 0xFFFF, 0xFB08, 0x05FF, 0xFEA0, 0x9772, 0xCD5B,
                                      0x867D, 0xFB9A, 0xC618, 0xC000, 0x2104, 0xF800 };
#define NUM_HATS 10   // ぼうしの総数（おにのツノ追加分含む）。カウント箇所はこの定数で統一すること
const char*    HAT_NAMES[NUM_HATS] = {
  "キャップ", "シルクハット", "リボン", "むぎわらぼうし", "たびがさ",
  "トマトぼうし", "にんじんぼうし", "わかめかんむり", "ハーブかんむり",
  "おにのツノ"
};
const char*    BODY_ACC_NAMES[8] = {
  "リボン", "ベルト", "肩掛けバッグ", "むしかご", "ひょうたん",
  "ブルーベリーネック", "いちごブローチ", "さくらんぼペンダント"
};
const char*    OMAMORI_NAMES[4]  = { "金運のおまもり", "豊作のおまもり", "たびのおまもり", "しあわせのおまもり" };
const int32_t  OMAMORI_PRICES[4] = { OMAMORI_KINUN_PRICE, OMAMORI_HOUSAKU_PRICE, OMAMORI_TABI_PRICE, OMAMORI_SHIAWASE_PRICE };
const uint16_t OMAMORI_COLORS[4] = { 0xFFE0, 0x4FE0, 0x07FF, 0xFB9A };  // 金・黄緑・水色・ピンク
bool    ownedSpray[11]   = {};
bool    ownedHat[NUM_HATS] = {};
bool    ownedBody[8]     = {};
bool    ownedOmamori[4]  = {};
#define NUM_FURN_OWN      47   // sum(FURN_NUM_VARS[i]-1)、setup()でfurnOwnOffset[]を算出
bool    ownedFurn[NUM_FURN_OWN] = {};  // furnOwnedIdx(cat,var) = furnOwnOffset[cat] + (var-1)
int8_t  furnOwnOffset[NUM_FURN_CAT];   // 各カテゴリの開始（絶対）idx、setup()で算出
int8_t  equippedFurn[9]  = {};  // 各カテゴリの選択バリアント（0=デフォルト）
int8_t  furnCursor       = 0;   // FURN_IDLE: 選択中カテゴリ（0..6）
int8_t  furnListCur      = 0;   // FURN: バリアントリストカーソル
uint8_t petColorIdx      = 0;
int8_t  equippedHat      = -1;
int8_t  equippedBody     = -1;
int8_t  equippedOmamori  = -1;  // -1=なし 0=金運 1=豊作 2=たび 3=しあわせ

// ===== 取引マン状態 =====
bool    traderPresent    = false;
uint8_t traderSpawnedDay = 0;
int8_t  tradeCursor      = 0;

// ===== 野菜買取マン状態 =====
bool    buyerPresent     = false;
bool    buyerForcedOn    = false;  // BUYERONデバッグ中は退場チェックをスキップ
uint8_t buyerSpawnedDay  = 0;
int8_t  buyoutCursor     = 0;
int8_t  buyoutScroll     = 0;

int8_t  shopCursor     = 0;   // MODE_SHOP: 現在セクション内の相対カーソル
int8_t  shopScroll     = 0;   // 同・相対スクロール
int8_t  shopTopCursor  = 0;   // MODE_SHOP_TOP: 0=きがえ 1=かぐ 2=そのた
int8_t  shopSubCursor  = 0;   // MODE_SHOP_SUB: サブカテゴリ選択
int8_t  shopSubScroll  = 0;
int8_t  shopSecStart   = 0;   // MODE_SHOP表示中セクションの開始（絶対）idx
int8_t  shopSecCount   = 1;   // 同・件数
int8_t  shopFurnSecStart[NUM_FURN_CAT];  // かぐ各カテゴリの開始（絶対）idx、setup()で算出

struct ShopSection { int8_t start; int8_t count; };
const ShopSection SHOP_SEC_KIGAE[4]       = { {0, 5}, {11, 4}, {15, 4}, {19, 4} };
const char*       SHOP_SEC_KIGAE_NAMES[4] = { "カラースプレー", "ぼうし", "からだ", "おまもり" };
#define SHOP_SEC_OTHER_START 5
#define SHOP_SEC_OTHER_COUNT 7   // たね2 + ちず4 + えいようざい1（カテゴリ分けせず一括表示）
// えいようざいはflat idx空間の外（そのた専用の末尾枠、relIdx==6固定）で特別扱いする

int8_t  kigaeCursor         = 0;
int8_t  kigaeScroll         = 0;
int8_t  kigaeCategoryCursor = 0;
int8_t  storageCursor  = 0;
int8_t  zukanMapCursor      = 0;
int8_t  zukanTreasureCursor = 0;
int8_t  zukanCursor          = 0;   // MODE_ZUKAN（トップ）: 0=たからもの 1=たね 2=はたけのみのり 3=きがえ 4=かぐ
int8_t  zukanKigaeCursor     = 0;   // MODE_ZUKAN_KIGAE: 0=スプレー 1=ぼうし 2=からだ 3=おまもり
int8_t  zukanKigaeListCursor = 0;
int8_t  zukanKigaeListScroll = 0;
int8_t  zukanFurnCursor      = 0;   // MODE_ZUKAN_FURN: 0..NUM_FURN_CAT-1
int8_t  zukanFurnScroll      = 0;
int8_t  zukanFurnListCursor  = 0;
const int8_t ZUKAN_KIGAE_COUNTS[4] = { 11, NUM_HATS, 8, 4 };  // スプレー/ぼうし/からだ/おまもり の件数
// カテゴリ名は SHOP_SEC_KIGAE_NAMES（おみせと共通）を再利用
bool     petDizzy      = false;
uint32_t dizzyEnd      = 0;
uint32_t lastWateredH  = 0;
uint32_t waterBonusH   = 0;
bool     soilWet       = false;

#define EIYOUZAI_PRICE 1000
int16_t eiyouzaiCount  = 0;   // えいようざい所持数（おみせ＞そのたで購入、なんども買える）
int8_t  eiyouzaiCursor = 0;   // MODE_HATA_EIYOU: 0=つかう 1=つかわない


void spawnCoin(uint32_t now) {
  coinLane    = random(4);
  coinY       = random(COIN_Y_MIN, COIN_Y_MAX + 1);
  coinExpire  = now + COIN_LIFE;
  coinVisible = true;
}
void startGame(uint32_t now) {
  activeGame = selectCursor;
  if (activeGame == 1) { enterVerticalMode(); startTansan(now); return; }
  if (activeGame == 2) { startHarvest(now); return; }
  if (activeGame == 3) { startOhana(now);   return; }
  gameRunning = true;
  gameOver    = false;
  gameScore   = 0;
  playerPos   = 0;
  coinFeverStreak = 0;
  gameEndMs   = now + (uint32_t)GAME_SECS * 1000;
  spawnCoin(now);
}

// Day30: ずかんの全項目（たからもの/たね/はたけのみのり/きがえ/かぐ/トロフィー）が
// すべて埋まっているかどうか。さんぽマップの「？？？」ひみつスポット出現判定に使う
bool isZukanComplete() {
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) if (treasureBits[i] != 0x7F) return false;
  for (int i = 0; i < NUM_SEEDS; i++) if (!seedEverGot[i])  return false;
  for (int i = 0; i < NUM_SEEDS; i++) if (!fruitEverGot[i]) return false;
  for (int i = 0; i < 11; i++)        if (!ownedSpray[i])   return false;
  for (int i = 0; i < NUM_HATS; i++)  if (!ownedHat[i])     return false;
  for (int i = 0; i < 8; i++)         if (!ownedBody[i])    return false;
  for (int i = 0; i < 4; i++)         if (!ownedOmamori[i]) return false;
  for (int i = 0; i < NUM_FURN_OWN; i++) if (!ownedFurn[i]) return false;
  for (int g = 0; g < 4; g++) {
    if (!trophyBronze[g] || !trophySilver[g] || !trophyGold[g])             return false;
    if (!trophyBronzeFever[g] || !trophySilverFever[g] || !trophyGoldFever[g]) return false;
  }
  return true;
}

void saveProgress() {
  Preferences prefs;
  prefs.begin("pet", false);
  prefs.putInt("wallet",    wallet);
  prefs.putInt("coinHi",    (int32_t)highScore);
  prefs.putInt("tansanHi",  (int32_t)tansanHighScore);
  prefs.putInt("harvestHi", (int32_t)harvestHighScore);
  prefs.putInt("ohanaHi",   (int32_t)ohanaHighScore);
  prefs.putBool("feverMode", feverMode);
  prefs.putInt("fevTix", (int32_t)feverTickets);
  prefs.putBool("fevUnlk",    feverUnlocked);
  prefs.putBool("fevUnlkMsg", feverUnlockMsgPending);
  prefs.putInt("coinHiF",    (int32_t)highScoreFever);
  prefs.putInt("tansanHiF",  (int32_t)tansanHighScoreFever);
  prefs.putInt("harvestHiF", (int32_t)harvestHighScoreFever);
  prefs.putInt("ohanaHiF",   (int32_t)ohanaHighScoreFever);
  for (int g = 0; g < 4; g++) {
    char kb[5], ks[5], kg[5];
    snprintf(kb, sizeof(kb), "t%db", g);
    snprintf(ks, sizeof(ks), "t%ds", g);
    snprintf(kg, sizeof(kg), "t%dg", g);
    prefs.putBool(kb, trophyBronze[g]);
    prefs.putBool(ks, trophySilver[g]);
    prefs.putBool(kg, trophyGold[g]);
    char kbf[6], ksf[6], kgf[6];
    snprintf(kbf, sizeof(kbf), "t%dbF", g);
    snprintf(ksf, sizeof(ksf), "t%dsF", g);
    snprintf(kgf, sizeof(kgf), "t%dgF", g);
    prefs.putBool(kbf, trophyBronzeFever[g]);
    prefs.putBool(ksf, trophySilverFever[g]);
    prefs.putBool(kgf, trophyGoldFever[g]);
  }
  for (int i = 0; i < 11; i++) {
    char k[6]; snprintf(k, sizeof(k), "spr%d", i);
    prefs.putBool(k, ownedSpray[i]);
  }
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
    char k[5]; snprintf(k, sizeof(k), "tr%d", i);
    prefs.putInt(k, (int32_t)treasureBits[i]);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[5]; snprintf(k, sizeof(k), "sd%d", i);
    prefs.putInt(k, (int32_t)seedStock[i]);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[6]; snprintf(k, sizeof(k), "seE%d", i);
    prefs.putBool(k, seedEverGot[i]);
  }
  prefs.putInt("eiyouz", (int32_t)eiyouzaiCount);
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
    char k[5]; snprintf(k, sizeof(k), "mu%d", i);
    prefs.putBool(k, mapUnlocked[i]);
  }
  prefs.putInt("mapVer", 1);
  prefs.putInt("petCol",  (int32_t)petColorIdx);
  for (int i = 0; i < NUM_HATS; i++) {
    char k[5]; snprintf(k, sizeof(k), "hat%d", i);
    prefs.putBool(k, ownedHat[i]);
  }
  for (int i = 0; i < 8; i++) {
    char k[5]; snprintf(k, sizeof(k), "bod%d", i);
    prefs.putBool(k, ownedBody[i]);
  }
  prefs.putInt("trOfrA", (int32_t)currentTradeOffers[0]);
  prefs.putInt("trOfrB", (int32_t)currentTradeOffers[1]);
  prefs.putInt("eqHat", (int32_t)equippedHat);
  prefs.putInt("eqBod", (int32_t)equippedBody);
  for (int i = 0; i < 4; i++) {
    char k[6]; snprintf(k, sizeof(k), "omm%d", i);
    prefs.putBool(k, ownedOmamori[i]);
  }
  prefs.putInt("eqOmm", (int32_t)equippedOmamori);
  prefs.putInt("oniRY", (int32_t)oniRewardYear);
  prefs.putInt("oniRM", (int32_t)oniRewardMonth);
  prefs.putInt("oniRD", (int32_t)oniRewardDay);
  prefs.putBool("secretSeen", secretEndingSeen);
  prefs.putBool("trdrPres", traderPresent);
  prefs.putInt("trdrDay",  (int32_t)traderSpawnedDay);
  prefs.putBool("buyPres", buyerPresent);
  prefs.putInt("buyDay",   (int32_t)buyerSpawnedDay);
  prefs.putBool("rtcSet", rtcSetDone);
  prefs.putBool("newsUnread", newsUnread);
  prefs.putInt("newsDay",     (int32_t)newsDay);
  prefs.putInt("newsHlIdx",   (int32_t)newsHeadlineIdx);
  prefs.putInt("farmState",  (int32_t)farmState);
  prefs.putInt("farmSeedT",  (int32_t)farmSeedType);
  prefs.putInt("farmPY",     (int32_t)farmPlantYear);
  prefs.putInt("farmPMo",    (int32_t)farmPlantMonth);
  prefs.putInt("farmPD",     (int32_t)farmPlantDay);
  prefs.putInt("farmPH",     (int32_t)farmPlantHour);
  prefs.putInt("lastWatH",  (int32_t)lastWateredH);
  prefs.putInt("waterBH",   (int32_t)waterBonusH);
  prefs.putBool("harvBonus", harvestBonusActive);
  prefs.putBool("sbLunch",  sbLunchShown);
  prefs.putBool("sbDinner", sbDinnerShown);
  prefs.putBool("sbBath",   sbBathShown);
  prefs.putInt("sbFlagDay", (int32_t)sbFlagDay);
  for (int i = 0; i < 4; i++) {
    char ku[8]; snprintf(ku, sizeof(ku), "sbBkU%d", i);
    prefs.putInt(ku, (int32_t)sbBlockUsed[i]);
    char kh[8]; snprintf(kh, sizeof(kh), "sbBkH%d", i);
    prefs.putInt(kh, (int32_t)sbBlockLastHour[i]);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[5]; snprintf(k, sizeof(k), "fr%d", i);
    prefs.putInt(k, (int32_t)farmFruits[i]);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[6]; snprintf(k, sizeof(k), "fuE%d", i);
    prefs.putBool(k, fruitEverGot[i]);
  }
  auto sdt = M5.Rtc.getDateTime();
  int32_t absMin = (int32_t)sdt.date.date * 1440 + sdt.time.hours * 60 + sdt.time.minutes;
  prefs.putInt("spPow",    (int32_t)sanpoPower);
  prefs.putInt("spAbsMin", absMin);
  for (int i = 0; i < NUM_FURN_OWN; i++) {
    char k[6]; snprintf(k, sizeof(k), "frO%d", i);
    prefs.putBool(k, ownedFurn[i]);
  }
  for (int i = 0; i < 9; i++) {
    char k[6]; snprintf(k, sizeof(k), "frE%d", i);
    prefs.putInt(k, (int32_t)equippedFurn[i]);
  }
  prefs.end();
}

void loadProgress() {
  Preferences prefs;
  prefs.begin("pet", true);
  wallet           = prefs.getInt("wallet",    0);
  highScore        = (int16_t)prefs.getInt("coinHi",    0);
  tansanHighScore  = (int16_t)prefs.getInt("tansanHi",  0);
  harvestHighScore = (int16_t)prefs.getInt("harvestHi", 0);
  ohanaHighScore   = (int16_t)prefs.getInt("ohanaHi",   0);
  feverMode             = prefs.getBool("feverMode", false);
  feverTickets          = (int16_t)prefs.getInt("fevTix", 0);
  feverUnlocked         = prefs.getBool("fevUnlk", false);
  feverUnlockMsgPending = prefs.getBool("fevUnlkMsg", false);
  if (!feverUnlocked) feverMode = false;  // ロック状態なら強制的にフィーバーOFF
  highScoreFever        = (int16_t)prefs.getInt("coinHiF",    0);
  tansanHighScoreFever  = (int16_t)prefs.getInt("tansanHiF",  0);
  harvestHighScoreFever = (int16_t)prefs.getInt("harvestHiF", 0);
  ohanaHighScoreFever   = (int16_t)prefs.getInt("ohanaHiF",   0);
  for (int g = 0; g < 4; g++) {
    char kb[5], ks[5], kg[5];
    snprintf(kb, sizeof(kb), "t%db", g);
    snprintf(ks, sizeof(ks), "t%ds", g);
    snprintf(kg, sizeof(kg), "t%dg", g);
    trophyBronze[g] = prefs.getBool(kb, false);
    trophySilver[g] = prefs.getBool(ks, false);
    trophyGold[g]   = prefs.getBool(kg, false);
    char kbf[6], ksf[6], kgf[6];
    snprintf(kbf, sizeof(kbf), "t%dbF", g);
    snprintf(ksf, sizeof(ksf), "t%dsF", g);
    snprintf(kgf, sizeof(kgf), "t%dgF", g);
    trophyBronzeFever[g] = prefs.getBool(kbf, false);
    trophySilverFever[g] = prefs.getBool(ksf, false);
    trophyGoldFever[g]   = prefs.getBool(kgf, false);
  }
  for (int i = 0; i < 11; i++) {
    char k[6]; snprintf(k, sizeof(k), "spr%d", i);
    ownedSpray[i] = prefs.getBool(k, false);
  }
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
    char k[5]; snprintf(k, sizeof(k), "tr%d", i);
    treasureBits[i] = (uint8_t)(prefs.getInt(k, 0) & 0x7F);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[5]; snprintf(k, sizeof(k), "sd%d", i);
    seedStock[i] = (uint8_t)constrain(prefs.getInt(k, 0), 0, 99);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[6]; snprintf(k, sizeof(k), "seE%d", i);
    seedEverGot[i] = prefs.getBool(k, false);
    if (seedStock[i] > 0) seedEverGot[i] = true;  // 既存プレイヤーの在庫を取りこぼさないための救済
  }
  eiyouzaiCount = (int16_t)constrain(prefs.getInt("eiyouz", 0), 0, 999);
  {
    int mapVer = prefs.getInt("mapVer", 0);
    for (int i = 0; i < NUM_SANPO_SPOTS; i++) {
      bool defUnlocked = (i < 3);
      if (mapVer < 1) mapUnlocked[i] = defUnlocked;
      else {
        char k[5]; snprintf(k, sizeof(k), "mu%d", i);
        mapUnlocked[i] = prefs.getBool(k, defUnlocked);
      }
    }
  }
  petColorIdx  = (uint8_t)prefs.getInt("petCol", 0);
  for (int i = 0; i < NUM_HATS; i++) {
    char k[5]; snprintf(k, sizeof(k), "hat%d", i);
    ownedHat[i] = prefs.getBool(k, false);
  }
  for (int i = 0; i < 8; i++) {
    char k[5]; snprintf(k, sizeof(k), "bod%d", i);
    ownedBody[i] = prefs.getBool(k, false);
  }
  equippedHat  = (int8_t)constrain(prefs.getInt("eqHat", -1), -1, 8);
  equippedBody = (int8_t)constrain(prefs.getInt("eqBod", -1), -1, 7);
  currentTradeOffers[0] = (int8_t)constrain(prefs.getInt("trOfrA", 0), 0, 14);
  currentTradeOffers[1] = (int8_t)constrain(prefs.getInt("trOfrB", 1), 0, 14);
  for (int i = 0; i < 4; i++) {
    char k[6]; snprintf(k, sizeof(k), "omm%d", i);
    ownedOmamori[i] = prefs.getBool(k, false);
  }
  equippedOmamori  = (int8_t)constrain(prefs.getInt("eqOmm", -1), -1, 3);
  oniRewardYear    = (uint16_t)prefs.getInt("oniRY", 0);
  oniRewardMonth   = (uint8_t)prefs.getInt("oniRM", 0);
  oniRewardDay     = (uint8_t)prefs.getInt("oniRD", 0);
  secretEndingSeen = prefs.getBool("secretSeen", false);
  traderPresent    = prefs.getBool("trdrPres", false);
  traderSpawnedDay = (uint8_t)prefs.getInt("trdrDay", 0);
  buyerPresent     = prefs.getBool("buyPres", false);
  buyerSpawnedDay  = (uint8_t)prefs.getInt("buyDay",  0);
  rtcSetDone   = prefs.getBool("rtcSet", false);
  newsUnread      = prefs.getBool("newsUnread", false);
  newsDay         = (uint8_t)prefs.getInt("newsDay",   0);
  newsHeadlineIdx = (uint8_t)prefs.getInt("newsHlIdx", 0);
  farmState      = (uint8_t)prefs.getInt("farmState", 0);
  farmSeedType   = (uint8_t)prefs.getInt("farmSeedT", 0);
  farmPlantYear  = (uint16_t)prefs.getInt("farmPY",   0);
  farmPlantMonth = (uint8_t)prefs.getInt("farmPMo",   0);
  farmPlantDay   = (uint8_t)prefs.getInt("farmPD",    0);
  farmPlantHour  = (uint8_t)prefs.getInt("farmPH",    0);
  lastWateredH   = (uint32_t)prefs.getInt("lastWatH", 0);
  waterBonusH    = (uint32_t)prefs.getInt("waterBH",  0);
  harvestBonusActive = prefs.getBool("harvBonus", false);
  sbLunchShown  = prefs.getBool("sbLunch",  false);
  sbDinnerShown = prefs.getBool("sbDinner", false);
  sbBathShown   = prefs.getBool("sbBath",   false);
  sbFlagDay     = (uint8_t)prefs.getInt("sbFlagDay", 0);
  for (int i = 0; i < 4; i++) {
    char ku[8]; snprintf(ku, sizeof(ku), "sbBkU%d", i);
    sbBlockUsed[i] = (uint8_t)prefs.getInt(ku, 0);
    char kh[8]; snprintf(kh, sizeof(kh), "sbBkH%d", i);
    sbBlockLastHour[i] = (uint8_t)prefs.getInt(kh, 255);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[5]; snprintf(k, sizeof(k), "fr%d", i);
    farmFruits[i] = (uint8_t)constrain(prefs.getInt(k, 0), 0, 99);
  }
  for (int i = 0; i < NUM_SEEDS; i++) {
    char k[6]; snprintf(k, sizeof(k), "fuE%d", i);
    fruitEverGot[i] = prefs.getBool(k, false);
    if (farmFruits[i] > 0) fruitEverGot[i] = true;  // 既存プレイヤーの在庫を取りこぼさないための救済
  }
  sanpoPower     = (int16_t)constrain(prefs.getInt("spPow", 0), 0, SANPO_POWER_MAX);
  savedPwrAbsMin = prefs.getInt("spAbsMin", -1);
  for (int i = 0; i < NUM_FURN_OWN; i++) {
    char k[6]; snprintf(k, sizeof(k), "frO%d", i);
    ownedFurn[i] = prefs.getBool(k, false);
  }
  for (int i = 0; i < 9; i++) {
    char k[6]; snprintf(k, sizeof(k), "frE%d", i);
    equippedFurn[i] = (int8_t)constrain(prefs.getInt(k, 0), 0, (int)FURN_NUM_VARS[i] - 1);
  }
  prefs.end();
}

void clearProgress() {
  wallet = 0;
  for (int g = 0; g < 4; g++) trophyBronze[g] = trophySilver[g] = trophyGold[g] = false;
  for (int g = 0; g < 4; g++) trophyBronzeFever[g] = trophySilverFever[g] = trophyGoldFever[g] = false;
  feverMode = false; coinFeverStreak = 0; feverTickets = 0;
  feverUnlocked = false; feverUnlockMsgPending = false; feverUnlockMsgEnd = 0;
  for (int i = 0; i < 11; i++) ownedSpray[i] = false;
  for (int i = 0; i < NUM_HATS; i++) ownedHat[i] = false;
  for (int i = 0; i < 8; i++) ownedBody[i] = false;
  currentTradeOffers[0] = 0; currentTradeOffers[1] = 1;
  for (int i = 0; i < 4; i++) ownedOmamori[i] = false;
  equippedHat = -1; equippedBody = -1; equippedOmamori = -1;
  oniRewardYear = 0; oniRewardMonth = 0; oniRewardDay = 0;
  secretEndingSeen = false;
  for (int i = 0; i < NUM_FURN_OWN; i++) ownedFurn[i] = false;
  for (int i = 0; i < 9; i++) equippedFurn[i] = 0;
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) treasureBits[i] = 0;
  for (int i = 0; i < NUM_SEEDS; i++) seedStock[i] = 0;
  for (int i = 0; i < NUM_SEEDS; i++) seedEverGot[i] = false;
  eiyouzaiCount = 0;
  for (int i = 0; i < NUM_SANPO_SPOTS; i++) mapUnlocked[i] = (i < 3);
  petColorIdx = 0;
  highScore = 0; tansanHighScore = 0; harvestHighScore = 0; ohanaHighScore = 0; newTrophyEarned = 0;
  highScoreFever = 0; tansanHighScoreFever = 0; harvestHighScoreFever = 0; ohanaHighScoreFever = 0;
  rtcSetDone = false;
  sanpoPower = 0; isOutside = false;
  traderPresent = false; traderSpawnedDay = 0;
  buyerPresent  = false; buyerSpawnedDay  = 0;
  newsUnread = false; newsDay = 0;
  farmState = 0; farmSeedType = 0;
  farmPlantYear = 0; farmPlantMonth = 0; farmPlantDay = 0; farmPlantHour = 0;
  lastWateredH = 0; waterBonusH = 0; soilWet = false;
  harvestBonusActive = false;
  for (int i = 0; i < NUM_SEEDS; i++) farmFruits[i] = 0;
  for (int i = 0; i < NUM_SEEDS; i++) fruitEverGot[i] = false;
  sbLunchShown = sbDinnerShown = sbBathShown = false; sbFlagDay = 0; standbyScene = 0;
  for (int i = 0; i < 4; i++) { sbBlockUsed[i] = 0; sbBlockLastHour[i] = 255; }
  Preferences prefs; prefs.begin("pet", false); prefs.clear(); prefs.end();
  appMode = MODE_SETUP; setupStep = 0; setupHour = 12; setupMin = 0;
  menuVisible = false;
}

void savePower() {
  auto dt = M5.Rtc.getDateTime();
  int32_t absMin = (int32_t)dt.date.date * 1440 + dt.time.hours * 60 + dt.time.minutes;
  Preferences prefs; prefs.begin("pet", false);
  prefs.putInt("spPow", (int32_t)sanpoPower);
  prefs.putInt("spAbsMin", absMin);
  prefs.end();
}

void awardGameResult(int16_t score, int8_t gameIdx) {
  if (equippedOmamori == 0) score = (int16_t)(score * 1.5f);
  wallet += score;
  newTrophyEarned = 0;
  bool* tb = feverMode ? trophyBronzeFever : trophyBronze;
  bool* ts = feverMode ? trophySilverFever : trophySilver;
  bool* tg = feverMode ? trophyGoldFever   : trophyGold;
  const int16_t* thrB = feverMode ? TROPHY_BRONZE_THR_FEVER : TROPHY_BRONZE_THR;
  const int16_t* thrS = feverMode ? TROPHY_SILVER_THR_FEVER : TROPHY_SILVER_THR;
  const int16_t* thrG = feverMode ? TROPHY_GOLD_THR_FEVER   : TROPHY_GOLD_THR;
  if (score >= thrB[gameIdx] && !tb[gameIdx]) { tb[gameIdx] = true; newTrophyEarned = 1; }
  if (score >= thrS[gameIdx] && !ts[gameIdx]) { ts[gameIdx] = true; newTrophyEarned = 2; }
  if (score >= thrG[gameIdx] && !tg[gameIdx]) { tg[gameIdx] = true; newTrophyEarned = 3; }
  // 通常モード全4ゲームで金トロフィーを取得したらフィーバーモード解放
  if (!feverMode && !feverUnlocked &&
      trophyGold[0] && trophyGold[1] && trophyGold[2] && trophyGold[3]) {
    feverUnlocked = true;
    feverUnlockMsgPending = true;
  }
  saveProgress();
}

// -----------------------------------------------------------------------
// ペット移動
// -----------------------------------------------------------------------
void updateMovement(uint32_t now) {
  if (petMode == IDLING) {
    if (now >= tModeEnd) {
      petMode = WANDERING;
      targetX = random(MOVE_X1, MOVE_X2 + 1);
      targetY = random(MOVE_Y1, MOVE_Y2 + 1);
      tPickTarget = now + random(3000, 6000);
    }
    return;
  }
  float dx = targetX - petFX, dy = targetY - petFY;
  float dist = sqrtf(dx * dx + dy * dy);
  if (dist < 3.0f) {
    if (random(5) < 2) { petMode = IDLING; tModeEnd = now + random(2000, 4500); }
    else {
      targetX = random(MOVE_X1, MOVE_X2 + 1);
      targetY = random(MOVE_Y1, MOVE_Y2 + 1);
      tPickTarget = now + random(2000, 5000);
    }
  } else if (now >= tPickTarget) {
    targetX = random(MOVE_X1, MOVE_X2 + 1);
    targetY = random(MOVE_Y1, MOVE_Y2 + 1);
    tPickTarget = now + random(2000, 5000);
  }
  if (dist > 0.5f) {
    float spd = min(dist * 0.04f, 0.6f);
    petFX += dx / dist * spd;
    petFY += dy / dist * spd;
  }
}

// -----------------------------------------------------------------------
// スクリーンショット
// -----------------------------------------------------------------------
void sendScreenshot() {
  Serial.print("SCREENSHOT "); Serial.print(W); Serial.print(" "); Serial.println(H);
  uint8_t rowBuf[W * 2];
  for (int16_t y = 0; y < H; y++) {
    for (int16_t x = 0; x < W; x++) {
      uint16_t c = spr.readPixel(x, y);
      rowBuf[x*2] = c >> 8; rowBuf[x*2+1] = c & 0xFF;
    }
    Serial.write(rowBuf, sizeof(rowBuf));
  }
  Serial.println();
  spr.setFont(&fonts::Font2);
  spr.setTextColor(TFT_RED, TFT_WHITE);
  spr.fillRect(W/2-28, H/2-8, 56, 16, TFT_WHITE);
  spr.drawString("[ SHOT! ]", W/2-26, H/2-5);
  spr.pushSprite(0, 0);
  delay(700);
}

// -----------------------------------------------------------------------
// Day25: 待ち受け画面フラグ管理
// -----------------------------------------------------------------------
void resetStandbyFlagsIfNewDay() {
  if (sbFlagDay != currentDay) {
    sbLunchShown = sbDinnerShown = sbBathShown = false;
    for (int i = 0; i < 4; i++) { sbBlockUsed[i] = 0; sbBlockLastHour[i] = 255; }
    sbFlagDay    = currentDay;
    saveProgress();
  }
}

// 起動時、現在時刻に応じた待ち受け画面を判定して appMode に反映する
void checkStandbyOnBoot() {
  resetStandbyFlagsIfNewDay();

  // 1～8時：フラグ管理なし・毎回表示
  if (currentHour >= 1 && currentHour <= 8) {
    standbyScene = STANDBY_SLEEP;
    appMode      = MODE_STANDBY;
    return;
  }

  // 12/19/20時：1日1回のみ表示
  uint8_t scene = 0;
  if      (currentHour == 12 && !sbLunchShown)  { scene = STANDBY_LUNCH;  sbLunchShown  = true; }
  else if (currentHour == 19 && !sbDinnerShown) { scene = STANDBY_DINNER; sbDinnerShown = true; }
  else if (currentHour == 20 && !sbBathShown)   { scene = STANDBY_BATH;   sbBathShown   = true; }
  if (scene != 0) {
    standbyScene = scene;
    appMode      = MODE_STANDBY;
    saveProgress();
    return;
  }

  // 9-11/13-16/17-18/21-23時：1時間に1回、未使用の候補（「なし」含む）からランダム抽選
  for (int i = 0; i < 4; i++) {
    const StandbyBlock& blk = STANDBY_BLOCKS[i];
    if (currentHour < blk.hourLo || currentHour > blk.hourHi) continue;
    if (sbBlockLastHour[i] == currentHour) return;  // この時間はすでに抽選済み
    sbBlockLastHour[i] = currentHour;
    uint8_t avail[4]; int n = 0;
    for (int c = 0; c < 4; c++) if (!((sbBlockUsed[i] >> c) & 1)) avail[n++] = (uint8_t)c;
    if (n > 0) {
      uint8_t pick = avail[random(n)];
      sbBlockUsed[i] |= (uint8_t)(1 << pick);
      if (pick < 3) {
        standbyScene = blk.scenes[pick];
        appMode      = MODE_STANDBY;
      }
    }
    saveProgress();
    return;
  }
}

// -----------------------------------------------------------------------
void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.begin(115200);
  M5.Display.setRotation(1);
  ledcAttach(BUZZ_PIN, 1000, 8);
  spr.createSprite(W, H);
  randomSeed(esp_random());
  M5.Display.setBrightness(120);

  // 家具カテゴリごとの開始(相対)idxを算出（var0=デフォルト分を除いた件数ずつ並ぶ）
  // furnOwnOffset[]はownedFurn[]用の0始まりオフセット、shopFurnSecStart[]はそれにおみせのidx23ベースを足したもの
  {
    int8_t fo = 0;
    for (int i = 0; i < NUM_FURN_CAT; i++) {
      furnOwnOffset[i]     = fo;
      shopFurnSecStart[i]  = (int8_t)(23 + fo);
      fo = (int8_t)(fo + FURN_NUM_VARS[i] - 1);
    }
  }

  loadProgress();
  if (savedPwrAbsMin >= 0) {
    auto dt = M5.Rtc.getDateTime();
    int32_t nowAbsMin = (int32_t)dt.date.date * 1440 + dt.time.hours * 60 + dt.time.minutes;
    int32_t elapsed = nowAbsMin - savedPwrAbsMin;
    if (elapsed < 0) elapsed += 31 * 1440;
    elapsed = constrain(elapsed, 0L, (int32_t)SANPO_POWER_MAX);
    sanpoPower = (int16_t)constrain((int32_t)sanpoPower + elapsed, 0, SANPO_POWER_MAX);
  }
  if (!rtcSetDone) {
    appMode = MODE_SETUP; setupStep = 0; setupHour = 12; setupMin = 0;
  } else {
    auto dt = M5.Rtc.getDateTime();
    currentHour  = (uint8_t)dt.time.hours;
    currentMin   = (uint8_t)dt.time.minutes;
    currentDay   = (uint8_t)dt.date.date;
    currentMonth = (uint8_t)dt.date.month;
    updateSeasonDailyFlags();
    if (currentHour >= 9 && newsDay != currentDay) {
      newsDay = currentDay;
      newsHeadlineIdx = (uint8_t)random(NUM_HEADLINES);
      newsUnread = true;
    }
    checkStandbyOnBoot();
  }
  redraw(millis());
}

void loop() {
  M5.update();
  uint32_t now = millis();

  static bool btnBLong = false;

  if (!(gameOver && (now - gameOverMs < RESULT_LOCK_MS))) {
    if (M5.BtnB.wasHold()) {
      btnBLong = true;
      if (appMode == MODE_STANDBY) {
        appMode = MODE_HOME; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SETUP) {
        if      (setupStep == 0) setupYear  = (uint16_t)(setupYear <= 2024 ? 2099 : setupYear - 1);
        else if (setupStep == 1) setupMonth = (uint8_t)(setupMonth <= 1 ? 12 : setupMonth - 1);
        else if (setupStep == 2) setupDay   = (uint8_t)(setupDay   <= 1 ? 31 : setupDay   - 1);
        else if (setupStep == 3) setupHour  = (setupHour + 23) % 24;
        else                     setupMin   = (setupMin  + 59) % 60;
        beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SELECT) {
        appMode = MODE_GAME; gameRunning = false; gameOver = false;
      } else if (appMode == MODE_GAME && (gameRunning || gameOver)) {
        if (activeGame == 1) { exitVerticalMode(); tansanPhase = TANSAN_IDLE; }
        appMode = MODE_GAME; gameRunning = false; gameOver = false;
      } else if (appMode == MODE_SETTINGS) {
        appMode = MODE_SETTINGS_IDLE; resetConfirm = false;
      } else if (appMode == MODE_STORAGE_SEED || appMode == MODE_STORAGE_FRUIT) {
        appMode = MODE_STORAGE;
      } else if (appMode == MODE_STORAGE) {
        appMode = MODE_STORAGE_IDLE;
      } else if (appMode == MODE_ZUKAN) {
        appMode = MODE_ZUKAN_IDLE;
      } else if (appMode == MODE_ZUKAN_TREASURE) {
        appMode = MODE_ZUKAN;
      } else if (appMode == MODE_ZUKAN_MAP) {
        appMode = MODE_ZUKAN_TREASURE;
      } else if (appMode == MODE_ZUKAN_DETAIL) {
        appMode = MODE_ZUKAN_MAP;
      } else if (appMode == MODE_ZUKAN_SEED || appMode == MODE_ZUKAN_FRUIT ||
                 appMode == MODE_ZUKAN_KIGAE || appMode == MODE_ZUKAN_FURN ||
                 appMode == MODE_ZUKAN_TROPHY) {
        appMode = MODE_ZUKAN;
      } else if (appMode == MODE_ZUKAN_KIGAE_LIST) {
        appMode = MODE_ZUKAN_KIGAE;
      } else if (appMode == MODE_ZUKAN_FURN_LIST) {
        appMode = MODE_ZUKAN_FURN;
      } else if (appMode == MODE_SHOP) {
        // そのた（サブ階層なし）から来た場合はTOPへ、それ以外はSUBへ戻る
        appMode = (shopTopCursor == 2) ? MODE_SHOP_TOP : MODE_SHOP_SUB;
        beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SHOP_SUB) {
        appMode = MODE_SHOP_TOP; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SHOP_TOP) {
        appMode = MODE_SHOP_IDLE;
      } else if (appMode == MODE_KIGAE_COLOR || appMode == MODE_KIGAE_HAT ||
                 appMode == MODE_KIGAE_BODY  || appMode == MODE_KIGAE_OMAMORI) {
        appMode = MODE_KIGAE;
      } else if (appMode == MODE_KIGAE) {
        appMode = MODE_KIGAE_IDLE;
      } else if (appMode == MODE_FURN) {
        appMode = MODE_FURN_CAT; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_FURN_CAT) {
        appMode = MODE_FURN_IDLE; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SANPO_EVENT_SHOP) {
        resolveEvShopCancel(now);
      } else if (appMode == MODE_SANPO_EVENT_TRADERQ) {
        resolveEvTraderGreet(now);
      } else if (appMode == MODE_SANPO_EVENT_TRADE2) {
        resolveEvTradeCancel(now);
      } else if (appMode == MODE_SANPO ||
                 appMode == MODE_SANPO_EVENT_ALERT ||
                 appMode == MODE_SANPO_EVENT_RESULT) {
        // さんぽ中・イベント表示中は無視
      } else if (appMode == MODE_SANPO_PREP || appMode == MODE_SANPO_MAP) {
        appMode = MODE_SANPO_IDLE; sanpoSecretSelected = false;
      } else if (appMode == MODE_SECRET_CAVE) {
        // BtnB長押しでは何もしない（誤操作防止。出口にフォーカスしてBtnAで戻る）
      } else if (appMode == MODE_NEWSPAPER) {
        appMode = MODE_OUTSIDE_POST;
      } else if (appMode == MODE_OUTSIDE_DOOR || appMode == MODE_OUTSIDE_POST ||
                 appMode == MODE_OUTSIDE_HATA || appMode == MODE_OUTSIDE_TRADER ||
                 appMode == MODE_OUTSIDE_BUYER || appMode == MODE_OUTSIDE_ONI) {
        appMode = MODE_OUTSIDE; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_TRADE) {
        appMode = MODE_OUTSIDE_TRADER; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_BUYOUT) {
        appMode = MODE_OUTSIDE_BUYER; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SEED_SELECT) {
        appMode = MODE_OUTSIDE_HATA; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_HATA_EIYOU) {
        appMode = MODE_OUTSIDE_HATA; beepPlay(BEEP_SELECT, 1, now);
      } else if (menuVisible) {
        menuVisible = false; appMode = isOutside ? MODE_OUTSIDE : MODE_HOME; resetConfirm = false;
      }
    }

    if (M5.BtnB.wasReleased()) {
      if (!btnBLong) {
        if (appMode == MODE_STANDBY) {
          appMode = MODE_HOME; beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_SETUP) {
          if      (setupStep == 0) setupYear  = (uint16_t)(setupYear >= 2099 ? 2024 : setupYear + 1);
          else if (setupStep == 1) setupMonth = (uint8_t)(setupMonth % 12 + 1);
          else if (setupStep == 2) setupDay   = (uint8_t)(setupDay   % 31 + 1);
          else if (setupStep == 3) setupHour  = (setupHour + 1) % 24;
          else                     setupMin   = (setupMin  + 1) % 60;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (!menuVisible) {
          if (appMode == MODE_NEWSPAPER) {
            appMode = MODE_OUTSIDE_POST; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SEED_SELECT) {
            seedSelectIdx = (seedSelectIdx + 1) % NUM_SEEDS;
            if (seedSelectIdx < seedSelectScroll) seedSelectScroll = seedSelectIdx;
            if (seedSelectIdx >= seedSelectScroll + 5) seedSelectScroll = seedSelectIdx - 4;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_OUTSIDE || appMode == MODE_OUTSIDE_DOOR ||
                     appMode == MODE_OUTSIDE_POST || appMode == MODE_OUTSIDE_HATA ||
                     appMode == MODE_OUTSIDE_TRADER || appMode == MODE_OUTSIDE_BUYER ||
                     appMode == MODE_OUTSIDE_ONI) {
            bool oniHere = isSetsubunDayNow();
            if (appMode == MODE_OUTSIDE || appMode == MODE_OUTSIDE_HATA) {
              if      (traderPresent) appMode = MODE_OUTSIDE_TRADER;
              else if (buyerPresent)  appMode = MODE_OUTSIDE_BUYER;
              else if (oniHere)       appMode = MODE_OUTSIDE_ONI;
              else                    appMode = MODE_OUTSIDE_DOOR;
            } else if (appMode == MODE_OUTSIDE_TRADER) {
              appMode = buyerPresent ? MODE_OUTSIDE_BUYER : (oniHere ? MODE_OUTSIDE_ONI : MODE_OUTSIDE_DOOR);
            } else if (appMode == MODE_OUTSIDE_BUYER) {
              appMode = oniHere ? MODE_OUTSIDE_ONI : MODE_OUTSIDE_DOOR;
            } else if (appMode == MODE_OUTSIDE_ONI)   appMode = MODE_OUTSIDE_DOOR;
            else if (appMode == MODE_OUTSIDE_DOOR)    appMode = MODE_OUTSIDE_POST;
            else                                       appMode = MODE_OUTSIDE_HATA;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_HATA_EIYOU) {
            eiyouzaiCursor = (int8_t)(1 - eiyouzaiCursor);
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_TRADE) {
            tradeCursor = (tradeCursor + 1) % 2;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_BUYOUT) {
            int cnt = 0;
            for (int i = 0; i < 9; i++) if (seedStock[i] > 0) cnt++;
            for (int i = 0; i < 9; i++) if (farmFruits[i] > 0) cnt++;
            if (cnt > 0) {
              buyoutCursor = (int8_t)((buyoutCursor + 1) % cnt);
              if (buyoutCursor < buyoutScroll) buyoutScroll = buyoutCursor;
              if (buyoutCursor >= buyoutScroll + 5) buyoutScroll = buyoutCursor - 4;
            }
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_CHOICE) {
            evChoiceCursor = 1 - evChoiceCursor;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_MASH) {
            evMashCount = min(evMashCount + 1, 200);
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_SHOP) {
            if (evShopCount > 1) {
              evShopCursor = (int8_t)((evShopCursor + 1) % evShopCount);
              beepPlay(BEEP_SELECT, 1, now);
            }
          } else if (appMode == MODE_SANPO_EVENT_FRUITGAME) {
            evFruitPlayerPos = (evFruitPlayerPos + 1) % 4;
            beepPlay(BEEP_MOVE, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_TRADERQ) {
            evTraderChoiceCursor = 1 - evTraderChoiceCursor;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_TRADE2) {
            evTradeCursor = 1 - evTradeCursor;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO ||
                     appMode == MODE_SANPO_EVENT_ALERT ||
                     appMode == MODE_SANPO_EVENT_RESULT ||
                     appMode == MODE_SANPO_EVENT_INEKARI) {
            // さんぽ中・イベント表示中は無視
          } else if (appMode == MODE_SECRET_CAVE) {
            secretCaveFocus = (uint8_t)((secretCaveFocus + 1) % 2);   // 0=出口 1=宝箱
            beepPlay(BEEP_SELECT, 1, now);
          } else {
            menuVisible = true; appMode = MODE_GAME;
            beepPlay(BEEP_SELECT, 1, now);
          }
        } else if (appMode == MODE_SELECT) {
          selectCursor = (selectCursor + 1) % (NUM_GAMES + (feverUnlocked ? 1 : 0));
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_GAME && gameRunning) {
          if (activeGame == 0) { playerPos = (playerPos + 1) % 4; beepPlay(BEEP_MOVE, 1, now); }
          else if (activeGame == 3) { ohanaUseBomb(now); }
        } else if (appMode == MODE_GAME && gameOver) {
          if (feverMode && feverTickets <= 0) {
            beepPlay(BEEP_MISS, 1, now);  // フィーバーチケットが足りないのでリプレイ不可
          } else {
            if (feverMode) { feverTickets--; saveProgress(); }
            newTrophyEarned = 0;
            if (activeGame == 1) startTansan(now);
            else                 startGame(now);
          }
        } else if (appMode == MODE_SETTINGS) {
          if (resetConfirm) resetConfirm = false;
          else { settingsCursor = (settingsCursor + 1) % 3; beepPlay(BEEP_SELECT, 1, now); }
        } else if (appMode == MODE_SHOP_TOP) {
          shopTopCursor = (int8_t)((shopTopCursor + 1) % 3);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_SHOP_SUB) {
          int8_t subCount = (shopTopCursor == 0) ? (int8_t)4 : (int8_t)NUM_FURN_CAT;
          shopSubCursor = (int8_t)((shopSubCursor + 1) % subCount);
          if (shopSubCursor < shopSubScroll) shopSubScroll = shopSubCursor;
          if (shopSubCursor >= shopSubScroll + 5) shopSubScroll = shopSubCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_SHOP) {
          shopCursor = (int8_t)((shopCursor + 1) % shopSecCount);
          if (shopCursor < shopScroll) shopScroll = shopCursor;
          if (shopCursor >= shopScroll + 5) shopScroll = shopCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_KIGAE) {
          kigaeCategoryCursor = (kigaeCategoryCursor + 1) % 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_KIGAE_COLOR) {
          int kcnt = 1; for (int i = 0; i < 11; i++) if (ownedSpray[i]) kcnt++;
          kigaeCursor = (int8_t)((kigaeCursor + 1) % kcnt);
          if (kigaeCursor < kigaeScroll) kigaeScroll = kigaeCursor;
          if (kigaeCursor >= kigaeScroll + 5) kigaeScroll = kigaeCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_KIGAE_HAT) {
          int hcnt = 1; for (int i = 0; i < NUM_HATS; i++) if (ownedHat[i]) hcnt++;
          kigaeCursor = (int8_t)((kigaeCursor + 1) % hcnt);
          if (kigaeCursor < kigaeScroll) kigaeScroll = kigaeCursor;
          if (kigaeCursor >= kigaeScroll + 5) kigaeScroll = kigaeCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_KIGAE_BODY) {
          int bcnt = 1; for (int i = 0; i < 8; i++) if (ownedBody[i]) bcnt++;
          kigaeCursor = (int8_t)((kigaeCursor + 1) % bcnt);
          if (kigaeCursor < kigaeScroll) kigaeScroll = kigaeCursor;
          if (kigaeCursor >= kigaeScroll + 5) kigaeScroll = kigaeCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_KIGAE_OMAMORI) {
          int ocnt = 1; for (int i = 0; i < 4; i++) if (ownedOmamori[i]) ocnt++;
          kigaeCursor = (int8_t)((kigaeCursor + 1) % ocnt);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_SANPO_MAP) {
          if (sanpoSecretSelected) {
            sanpoSecretSelected = false;
            sanpoSpotIdx = 0;
          } else if (sanpoSpotIdx == NUM_SANPO_SPOTS - 1 && isZukanComplete()) {
            sanpoSecretSelected = true;
          } else {
            sanpoSpotIdx = (int8_t)((sanpoSpotIdx + 1) % NUM_SANPO_SPOTS);
          }
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN) {
          zukanCursor = (int8_t)((zukanCursor + 1) % 6);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_TREASURE) {
          zukanMapCursor = (int8_t)((zukanMapCursor + 1) % NUM_SANPO_SPOTS);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_MAP) {
          zukanTreasureCursor = (int8_t)((zukanTreasureCursor + 1) % 7);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_DETAIL) {
          appMode = MODE_ZUKAN_MAP; beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_SEED || appMode == MODE_ZUKAN_FRUIT || appMode == MODE_ZUKAN_TROPHY) {
          // 表示のみ、カーソルなし（そうこのグリッドと同じ）
        } else if (appMode == MODE_ZUKAN_KIGAE) {
          zukanKigaeCursor = (int8_t)((zukanKigaeCursor + 1) % 4);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_KIGAE_LIST) {
          int8_t cnt = ZUKAN_KIGAE_COUNTS[zukanKigaeCursor];
          zukanKigaeListCursor = (int8_t)((zukanKigaeListCursor + 1) % cnt);
          if (zukanKigaeListCursor < zukanKigaeListScroll) zukanKigaeListScroll = zukanKigaeListCursor;
          if (zukanKigaeListCursor >= zukanKigaeListScroll + 5) zukanKigaeListScroll = zukanKigaeListCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_FURN) {
          zukanFurnCursor = (int8_t)((zukanFurnCursor + 1) % NUM_FURN_CAT);
          if (zukanFurnCursor < zukanFurnScroll) zukanFurnScroll = zukanFurnCursor;
          if (zukanFurnCursor >= zukanFurnScroll + 5) zukanFurnScroll = zukanFurnCursor - 4;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_ZUKAN_FURN_LIST) {
          int8_t cnt = (int8_t)FURN_NUM_VARS[zukanFurnCursor];
          zukanFurnListCursor = (int8_t)((zukanFurnListCursor + 1) % cnt);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_STORAGE) {
          storageCategoryCursor = (storageCategoryCursor + 1) % 2;
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_STORAGE_SEED || appMode == MODE_STORAGE_FRUIT) {
          // 無視
        } else if (appMode == MODE_FURN_CAT) {
          furnCursor = (int8_t)((furnCursor + 1) % NUM_FURN_CAT);
          beepPlay(BEEP_SELECT, 1, now);
        } else if (appMode == MODE_FURN) {
          furnListCur = (int8_t)((furnListCur + 1) % FURN_NUM_VARS[furnCursor]);
          beepPlay(BEEP_SELECT, 1, now);
        } else {
          if      (appMode == MODE_HOME || appMode == MODE_GAME) appMode = MODE_SANPO_IDLE;
          else if (appMode == MODE_SANPO_IDLE)                   appMode = MODE_SHOP_IDLE;
          else if (appMode == MODE_SHOP_IDLE)                    appMode = MODE_KIGAE_IDLE;
          else if (appMode == MODE_KIGAE_IDLE)                   appMode = MODE_FURN_IDLE;
          else if (appMode == MODE_FURN_IDLE)                    appMode = MODE_STORAGE_IDLE;
          else if (appMode == MODE_STORAGE_IDLE)                 appMode = MODE_ZUKAN_IDLE;
          else if (appMode == MODE_ZUKAN_IDLE)                   appMode = MODE_SETTINGS_IDLE;
          else if (appMode == MODE_SETTINGS_IDLE)                appMode = MODE_DOOR_IDLE;
          else { appMode = MODE_GAME; resetConfirm = false; }
          currentSpeech = nullptr;
          beepPlay(BEEP_SELECT, 1, now);
        }
      }
      btnBLong = false;
    }

    if (M5.BtnA.wasPressed()) {
      if (appMode == MODE_STANDBY) {
        appMode = MODE_HOME; beepPlay(BEEP_SELECT, 1, now);
      } else if (appMode == MODE_SETUP) {
        if (setupStep < 4) {
          setupStep++; beepPlay(BEEP_SELECT, 1, now);
        } else {
          m5::rtc_datetime_t dt;
          dt.date = { setupYear, setupMonth, setupDay, 0 };
          dt.time = { setupHour, setupMin, 0 };
          M5.Rtc.setDateTime(dt);
          currentHour = setupHour; currentMin = setupMin; currentDay = setupDay;
          rtcSetDone = true; saveProgress();
          appMode = MODE_HOME; beepPlay(BEEP_CATCH, 2, now);
        }
      } else {
        bool roomVisible = (appMode == MODE_HOME || appMode == MODE_OUTSIDE ||
                           (appMode == MODE_GAME && !gameRunning && !gameOver && activeGame == 0));
        if (!menuVisible && !isVertical && roomVisible) {
          currentSpeech = SPEECHES[random(NUM_SPEECHES)];
          speechEnd = now + 2500;
          beepPlay(BEEP_SPEECH, 2, now);
        } else {
          if (appMode == MODE_SANPO_IDLE) {
            appMode = MODE_SANPO_MAP; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_MAP) {
            if (sanpoSecretSelected) {
              // ひみつスポットへ出発（さんぽパワーは消費しない）
              sanpoSecretSelected = false;
              if (secretEndingSeen) {
                // 2回目以降：洞窟へ直接移動してフリーローム
                secretCaveFocus = 0;
                appMode         = MODE_SECRET_CAVE;
              } else {
                // 初回：暗闇を歩く演出から
                secretPhase        = 0;
                secretPhaseStart   = now;
                secretPhaseEnd     = now + 3000;
                secretReturnToCave = false;
                appMode            = MODE_SECRET_ENDING;
              }
              menuVisible = false;
              beepPlay(BEEP_SELECT, 1, now);
            } else if (!mapUnlocked[sanpoSpotIdx]) {
              beepPlay(BEEP_MISS, 1, now);
            } else if (sanpoPower >= SANPO_COST) {
              sanpoPower         -= SANPO_COST;
              sanpoEndMs          = now + SANPO_DURATION;
              sanpoWalkX          = -20;
              sanpoEventTriggered = false;   // イベントフラグリセット
              appMode             = MODE_SANPO;
              menuVisible         = false;
              savePower(); beepPlay(BEEP_OPEN, 4, now);
            } else {
              beepPlay(BEEP_MISS, 1, now);
            }
          } else if (appMode == MODE_SECRET_CAVE) {
            if (secretCaveFocus == 0) {
              // 出口 → メイン画面に戻る
              appMode = MODE_HOME; menuVisible = false;
              beepPlay(BEEP_SELECT, 1, now);
            } else {
              // 宝箱 → ゲームクリア画面（終わったら洞窟に戻る）
              secretPhase        = 4;
              secretPhaseStart   = now;
              secretPhaseEnd     = now + 4000;
              secretReturnToCave = true;
              appMode            = MODE_SECRET_ENDING;
              beepPlay(BEEP_TREASURE, 7, now);
            }
          } else if (appMode == MODE_SHOP_IDLE) {
            appMode = MODE_SHOP_TOP; shopTopCursor = 0;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_KIGAE_IDLE) {
            appMode = MODE_KIGAE; kigaeCategoryCursor = 0;
          } else if (appMode == MODE_SHOP_TOP) {
            if (shopTopCursor == 2) {
              // そのた：種+地図をサブ階層なしで一括表示
              shopSecStart = SHOP_SEC_OTHER_START; shopSecCount = SHOP_SEC_OTHER_COUNT;
              appMode = MODE_SHOP; shopCursor = 0; shopScroll = 0;
            } else {
              appMode = MODE_SHOP_SUB; shopSubCursor = 0; shopSubScroll = 0;
            }
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SHOP_SUB) {
            if (shopTopCursor == 0) {
              shopSecStart = SHOP_SEC_KIGAE[shopSubCursor].start;
              shopSecCount = SHOP_SEC_KIGAE[shopSubCursor].count;
            } else {
              shopSecStart = shopFurnSecStart[shopSubCursor];
              shopSecCount = (int8_t)(FURN_NUM_VARS[shopSubCursor] - 1);
            }
            appMode = MODE_SHOP; shopCursor = 0; shopScroll = 0;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SHOP && shopTopCursor == 2 && shopCursor == 6) {
            // えいようざい（flat idx空間の外、そのた専用の末尾枠。何個でも購入可）
            if (wallet >= EIYOUZAI_PRICE) {
              wallet -= EIYOUZAI_PRICE; eiyouzaiCount++;
              saveProgress(); beepPlay(BEEP_CATCH, 2, now);
            } else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_SHOP) {
            int idx = shopSecStart + shopCursor;
            if (idx < 5) {
              if (!ownedSpray[idx] && wallet >= SPRAY_PRICE) {
                wallet -= SPRAY_PRICE; ownedSpray[idx] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else if (idx < 7) {
              int si = idx - 5;
              if (wallet >= SEED_PRICE && seedStock[si] < 99) {
                wallet -= SEED_PRICE; seedStock[si]++; seedEverGot[si] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else if (idx < 11) {
              int mi = idx - 7; int spotIdx = (int)MAP_SHOP_SPOT[mi];
              if (!mapUnlocked[spotIdx] && wallet >= MAP_PRICE) {
                wallet -= MAP_PRICE; mapUnlocked[spotIdx] = true;
                saveProgress(); beepPlay(BEEP_OPEN, 4, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else if (idx < 15) {
              int hi = idx - 11;
              if (!ownedHat[hi] && wallet >= HAT_PRICE) {
                wallet -= HAT_PRICE; ownedHat[hi] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else if (idx < 19) {
              int bi = idx - 15;
              if (!ownedBody[bi] && wallet >= BODY_ACC_PRICE) {
                wallet -= BODY_ACC_PRICE; ownedBody[bi] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else if (idx < 23) {
              int oi = idx - 19;
              if (!ownedOmamori[oi] && wallet >= OMAMORI_PRICES[oi]) {
                wallet -= OMAMORI_PRICES[oi]; ownedOmamori[oi] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            } else {
              // 家具 (idx 23-69 → ownedFurn[0..46])
              int fi = idx - 23;
              if (!ownedFurn[fi] && wallet >= FURN_SHOP_PRICES[fi]) {
                wallet -= FURN_SHOP_PRICES[fi]; ownedFurn[fi] = true;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else beepPlay(BEEP_MISS, 1, now);
            }
          } else if (appMode == MODE_KIGAE) {
            if (kigaeCategoryCursor == 0) {
              appMode = MODE_KIGAE_COLOR; kigaeCursor = 0; kigaeScroll = 0;
              int pos = 1;
              for (int i = 0; i < 11; i++) if (ownedSpray[i]) {
                if ((int)petColorIdx == i + 1) { kigaeCursor = (int8_t)pos; break; }
                pos++;
              }
              if (kigaeCursor >= 5) kigaeScroll = kigaeCursor - 4;
            } else if (kigaeCategoryCursor == 1) {
              appMode = MODE_KIGAE_HAT; kigaeCursor = 0; kigaeScroll = 0;
              int pos = 1;
              for (int i = 0; i < NUM_HATS; i++) if (ownedHat[i]) {
                if (equippedHat == (int8_t)i) { kigaeCursor = (int8_t)pos; break; }
                pos++;
              }
              if (kigaeCursor >= 5) kigaeScroll = kigaeCursor - 4;
            } else if (kigaeCategoryCursor == 2) {
              appMode = MODE_KIGAE_BODY; kigaeCursor = 0; kigaeScroll = 0;
              int pos = 1;
              for (int i = 0; i < 8; i++) if (ownedBody[i]) {
                if (equippedBody == (int8_t)i) { kigaeCursor = (int8_t)pos; break; }
                pos++;
              }
              if (kigaeCursor >= 5) kigaeScroll = kigaeCursor - 4;
            } else {
              appMode = MODE_KIGAE_OMAMORI; kigaeCursor = 0;
              int pos = 1;
              for (int i = 0; i < 4; i++) if (ownedOmamori[i]) {
                if (equippedOmamori == (int8_t)i) { kigaeCursor = (int8_t)pos; break; }
                pos++;
              }
            }
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_KIGAE_COLOR) {
            int availIdx[12], acnt = 0;
            availIdx[acnt++] = 0;
            for (int i = 0; i < 11; i++) if (ownedSpray[i]) availIdx[acnt++] = i + 1;
            if (kigaeCursor < acnt) { petColorIdx = (uint8_t)availIdx[kigaeCursor]; saveProgress(); beepPlay(BEEP_SELECT, 1, now); }
          } else if (appMode == MODE_KIGAE_HAT) {
            int8_t hatList[NUM_HATS + 1]; int hcnt = 0;
            hatList[hcnt++] = -1;
            for (int i = 0; i < NUM_HATS; i++) if (ownedHat[i]) hatList[hcnt++] = (int8_t)i;
            if (kigaeCursor < hcnt) { equippedHat = hatList[kigaeCursor]; saveProgress(); beepPlay(BEEP_SELECT, 1, now); }
          } else if (appMode == MODE_KIGAE_BODY) {
            int8_t bodyList[9]; int bcnt = 0;
            bodyList[bcnt++] = -1;
            for (int i = 0; i < 8; i++) if (ownedBody[i]) bodyList[bcnt++] = (int8_t)i;
            if (kigaeCursor < bcnt) { equippedBody = bodyList[kigaeCursor]; saveProgress(); beepPlay(BEEP_SELECT, 1, now); }
          } else if (appMode == MODE_KIGAE_OMAMORI) {
            int8_t oList[5]; int ocnt = 0;
            oList[ocnt++] = -1;
            for (int i = 0; i < 4; i++) if (ownedOmamori[i]) oList[ocnt++] = (int8_t)i;
            if (kigaeCursor < ocnt) { equippedOmamori = oList[kigaeCursor]; saveProgress(); beepPlay(BEEP_SELECT, 1, now); }
          } else if (appMode == MODE_SETTINGS_IDLE) {
            appMode = MODE_SETTINGS; settingsCursor = 0;
          } else if (appMode == MODE_STORAGE_IDLE) {
            appMode = MODE_STORAGE; storageCategoryCursor = 0;
          } else if (appMode == MODE_STORAGE) {
            if (storageCategoryCursor == 0) appMode = MODE_STORAGE_SEED;
            else                             appMode = MODE_STORAGE_FRUIT;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_STORAGE_SEED || appMode == MODE_STORAGE_FRUIT) {
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_ZUKAN_IDLE) {
            appMode = MODE_ZUKAN; zukanCursor = 0;
          } else if (appMode == MODE_ZUKAN) {
            beepPlay(BEEP_SELECT, 1, now);
            if (zukanCursor == 0)      { appMode = MODE_ZUKAN_TREASURE; }
            else if (zukanCursor == 1) { appMode = MODE_ZUKAN_SEED; }
            else if (zukanCursor == 2) { appMode = MODE_ZUKAN_FRUIT; }
            else if (zukanCursor == 3) { appMode = MODE_ZUKAN_KIGAE; zukanKigaeCursor = 0; }
            else if (zukanCursor == 4) { appMode = MODE_ZUKAN_FURN; zukanFurnCursor = 0; zukanFurnScroll = 0; }
            else                       { appMode = MODE_ZUKAN_TROPHY; }
          } else if (appMode == MODE_ZUKAN_TREASURE) {
            if (mapUnlocked[zukanMapCursor]) { appMode = MODE_ZUKAN_MAP; zukanTreasureCursor = 0; beepPlay(BEEP_SELECT, 1, now); }
            else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_ZUKAN_MAP) {
            if (!mapUnlocked[zukanMapCursor]) beepPlay(BEEP_MISS, 1, now);
            else if ((treasureBits[zukanMapCursor] >> zukanTreasureCursor) & 1) { appMode = MODE_ZUKAN_DETAIL; beepPlay(BEEP_SELECT, 1, now); }
            else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_ZUKAN_DETAIL) {
            appMode = MODE_ZUKAN_MAP; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_ZUKAN_SEED || appMode == MODE_ZUKAN_FRUIT || appMode == MODE_ZUKAN_TROPHY) {
            // 図鑑表示のみ（そうこと同じくカーソル操作なし）
          } else if (appMode == MODE_ZUKAN_KIGAE) {
            appMode = MODE_ZUKAN_KIGAE_LIST; zukanKigaeListCursor = 0; zukanKigaeListScroll = 0;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_ZUKAN_KIGAE_LIST) {
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_ZUKAN_FURN) {
            appMode = MODE_ZUKAN_FURN_LIST; zukanFurnListCursor = 0;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_ZUKAN_FURN_LIST) {
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_FURN_IDLE) {
            appMode = MODE_FURN_CAT;
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_FURN_CAT) {
            appMode = MODE_FURN;
            furnListCur = equippedFurn[furnCursor];
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_FURN) {
            int v = (int)furnListCur;
            if (v == 0) {
              equippedFurn[furnCursor] = 0;
              saveProgress(); beepPlay(BEEP_SELECT, 1, now);
            } else {
              int fi = furnOwnedIdx(furnCursor, v);
              if (ownedFurn[fi]) {
                equippedFurn[furnCursor] = (int8_t)v;
                saveProgress(); beepPlay(BEEP_SELECT, 1, now);
              } else if (wallet >= FURN_SHOP_PRICES[fi]) {
                wallet -= FURN_SHOP_PRICES[fi]; ownedFurn[fi] = true;
                equippedFurn[furnCursor] = (int8_t)v;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else {
                beepPlay(BEEP_MISS, 1, now);
              }
            }
          } else if (appMode == MODE_DOOR_IDLE) {
            isOutside = true; appMode = MODE_OUTSIDE; menuVisible = false; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_OUTSIDE_DOOR) {
            isOutside = false; appMode = MODE_HOME; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_OUTSIDE_POST) {
            if (newsDay == currentDay) {
              bool gotBonus = false;
              if (newsUnread) {
                bool isBonusNews = (newsHeadlineIdx >= NEWS_BONUS_START &&
                                    newsHeadlineIdx <  NEWS_BONUS_START + NEWS_BONUS_COUNT);
                feverTickets += isBonusNews ? 3 : 1;  // 朝刊を確認したらフィーバーチケット（特別見出しは3枚）
                newsTicketBonus = isBonusNews;
                newsTicketMsgEnd = now + (isBonusNews ? 3000 : 2000);
                gotBonus = isBonusNews;
                saveProgress();
              }
              newsUnread = false; appMode = MODE_NEWSPAPER;
              beepPlay(gotBonus ? BEEP_TREASURE : BEEP_CATCH, gotBonus ? 7 : 2, now);
            }
            else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_OUTSIDE_HATA) {
            if (farmState == 0) {
              seedSelectIdx = 0;
              for (int i = 0; i < NUM_SEEDS; i++) if (seedStock[i] > 0) { seedSelectIdx = i; break; }
              appMode = MODE_SEED_SELECT; beepPlay(BEEP_SELECT, 1, now);
            } else if (farmState == 4) {
              int harvestAmt = harvestBonusActive ? 6 : 3;
              farmFruits[farmSeedType] = (uint8_t)min((int)farmFruits[farmSeedType] + harvestAmt, 99);
              fruitEverGot[farmSeedType] = true;
              harvestBonusActive = false;
              farmState = 0; lastWateredH = 0; waterBonusH = 0; soilWet = false;
              saveProgress(); beepPlay(BEEP_CATCH, 2, now);
            } else if (soilWet && eiyouzaiCount > 0) {
              // 水やり済み（クールダウン中）＋えいようざい所持中のみ使用確認を出す
              appMode = MODE_HATA_EIYOU; eiyouzaiCursor = 0;
              beepPlay(BEEP_SELECT, 1, now);
            } else {
              auto wdt = M5.Rtc.getDateTime();
              uint32_t nowH = absHours(wdt.date.year, wdt.date.month, wdt.date.date, wdt.time.hours);
              bool canWater = (lastWateredH == 0 || nowH - lastWateredH >= 12);
              if (canWater) {
                waterBonusH += (equippedOmamori == 1) ? 4 : 2; lastWateredH = nowH; soilWet = true;
                uint32_t plantH  = absHours(farmPlantYear, farmPlantMonth, farmPlantDay, farmPlantHour);
                uint32_t elapsed = (nowH - plantH) + waterBonusH;
                uint8_t  newSt   = (elapsed >= 24) ? 4 : (elapsed >= 16) ? 3 : (elapsed >= 8) ? 2 : 1;
                if (newSt > farmState) {
                  farmState = newSt;
                  currentSpeech = (farmState == 4) ? "ミノッタ！" : "オオキク ナッタ！";
                } else currentSpeech = "ミズ アゲタヨ！";
                speechEnd = now + 2500;
                saveProgress(); beepPlay(BEEP_CATCH, 2, now);
              } else {
                currentSpeech = "マダ シメッテル"; speechEnd = now + 2500;
                beepPlay(BEEP_MISS, 1, now);
              }
            }
          } else if (appMode == MODE_HATA_EIYOU) {
            if (eiyouzaiCursor == 0) {
              eiyouzaiCount--;
              if (farmState < 4) farmState++;
              currentSpeech = (farmState == 4) ? "ミノッタ！" : "ググッと ノビタ！";
              speechEnd = now + 2500;
              saveProgress(); beepPlay(BEEP_OPEN, 4, now);
            } else {
              beepPlay(BEEP_SELECT, 1, now);
            }
            appMode = MODE_OUTSIDE_HATA;
          } else if (appMode == MODE_OUTSIDE_TRADER) {
            if (traderPresent) {
              tradeCursor = 0;
              appMode = MODE_TRADE;
              beepPlay(BEEP_SELECT, 1, now);
            }
          } else if (appMode == MODE_OUTSIDE_BUYER) {
            if (buyerPresent) {
              buyoutCursor = 0; buyoutScroll = 0;
              appMode = MODE_BUYOUT;
              beepPlay(BEEP_SELECT, 1, now);
            }
          } else if (appMode == MODE_OUTSIDE_ONI) {
            if (isSetsubunDayNow()) {
              auto dt = M5.Rtc.getDateTime();
              bool alreadyGivenToday = (oniRewardYear == dt.date.year &&
                                        oniRewardMonth == dt.date.month &&
                                        oniRewardDay   == dt.date.date);
              if (!alreadyGivenToday) {
                oniRewardYear = dt.date.year; oniRewardMonth = dt.date.month; oniRewardDay = dt.date.date;
                if (!ownedHat[9]) {
                  ownedHat[9] = true;
                  oniSpeech = "「ぼうし：おにのツノ」を もらった！";
                } else {
                  feverTickets++;
                  oniSpeech = "フィーバーチケットを 1まい もらった！";
                }
                oniSpeechEnd = now + 2500;
                saveProgress();
                beepPlay(BEEP_TREASURE, 7, now);
              } else {
                oniSpeech = "ガオー";
                oniSpeechEnd = now + 2000;
                beepPlay(BEEP_SELECT, 1, now);
              }
            }
          } else if (appMode == MODE_BUYOUT) {
            // 売るリストを構築して選択アイテムを1個売り
            int cnt = 0; bool sold = false; int32_t earned = 0;
            for (int i = 0; i < 9 && !sold; i++) {
              if (seedStock[i] > 0) {
                if (cnt == (int)buyoutCursor) {
                  earned = (int32_t)SEED_SELL_PRICE[i];
                  wallet += earned; seedStock[i]--; sold = true;
                }
                cnt++;
              }
            }
            for (int i = 0; i < 9 && !sold; i++) {
              if (farmFruits[i] > 0) {
                if (cnt == (int)buyoutCursor) {
                  earned = (int32_t)FRUIT_SELL_PRICE[i];
                  wallet += earned; farmFruits[i]--; sold = true;
                }
                cnt++;
              }
            }
            if (sold) {
              int newCnt = 0;
              for (int i = 0; i < 9; i++) if (seedStock[i]  > 0) newCnt++;
              for (int i = 0; i < 9; i++) if (farmFruits[i] > 0) newCnt++;
              if (newCnt == 0) { appMode = MODE_OUTSIDE_BUYER; }
              else {
                if (buyoutCursor >= newCnt) buyoutCursor = (int8_t)(newCnt - 1);
                if (buyoutCursor < buyoutScroll) buyoutScroll = buyoutCursor;
              }
              saveProgress(); beepPlay(BEEP_OPEN, 4, now);
            } else { beepPlay(BEEP_MISS, 1, now); }
          } else if (appMode == MODE_TRADE) {
            const TradeOffer& offer = TRADE_OFFERS[currentTradeOffers[tradeCursor]];
            bool canAfford = (farmFruits[offer.fruitIdx] >= (int)offer.fruitCost);
            if (offer.fruit2Idx >= 0) canAfford = canAfford && (farmFruits[offer.fruit2Idx] >= (int)offer.fruit2Cost);
            bool alreadyOwned;
            if      (offer.rewardType == 0) alreadyOwned = ownedHat[offer.rewardIdx];
            else if (offer.rewardType == 1) alreadyOwned = ownedBody[offer.rewardIdx];
            else                            alreadyOwned = ownedSpray[offer.rewardIdx];
            if (canAfford && !alreadyOwned) {
              farmFruits[offer.fruitIdx] -= offer.fruitCost;
              if (offer.fruit2Idx >= 0) farmFruits[offer.fruit2Idx] -= offer.fruit2Cost;
              if      (offer.rewardType == 0) ownedHat[offer.rewardIdx] = true;
              else if (offer.rewardType == 1) ownedBody[offer.rewardIdx] = true;
              else                            ownedSpray[offer.rewardIdx] = true;
              traderPresent = false;
              saveProgress();
              appMode = MODE_OUTSIDE;
              beepPlay(BEEP_OPEN, 4, now);
            } else {
              beepPlay(BEEP_MISS, 1, now);
            }
          } else if (appMode == MODE_SEED_SELECT) {
            if (seedStock[seedSelectIdx] > 0) {
              farmSeedType = (uint8_t)seedSelectIdx; seedStock[farmSeedType]--;
              auto dt = M5.Rtc.getDateTime();
              farmPlantYear = dt.date.year; farmPlantMonth = dt.date.month;
              farmPlantDay  = dt.date.date; farmPlantHour  = dt.time.hours;
              farmState = 1; lastWateredH = 0; waterBonusH = 0; soilWet = false;
              appMode = MODE_OUTSIDE_HATA; saveProgress(); beepPlay(BEEP_OPEN, 4, now);
            } else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_NEWSPAPER) {
            appMode = MODE_OUTSIDE_POST; beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SETTINGS) {
            if (settingsCursor == 0) {
              volLevel = (volLevel + 1) % 3; beepPlay(BEEP_SELECT, 1, now);
            } else if (settingsCursor == 1) {
              brightLevel = (brightLevel + 1) % 3;
              const uint8_t BV[] = { 200, 120, 40 };
              M5.Display.setBrightness(BV[brightLevel]); beepPlay(BEEP_SELECT, 1, now);
            } else {
              if (!resetConfirm) resetConfirm = true;
              else { clearProgress(); resetConfirm = false; beepPlay(BEEP_CATCH, 2, now); }
            }
          } else if (appMode == MODE_SELECT) {
            if (feverUnlocked && selectCursor == NUM_GAMES) {
              feverMode = !feverMode;
              saveProgress();
              beepPlay(BEEP_SELECT, 1, now);
            } else if (feverMode && feverTickets <= 0) {
              beepPlay(BEEP_MISS, 1, now);  // フィーバーチケットが足りない
            } else {
              if (feverMode) { feverTickets--; saveProgress(); }
              appMode = MODE_GAME; startGame(now);
            }
          } else if (appMode == MODE_GAME) {
            if (gameRunning && coinVisible && activeGame == 0) {
              if (playerPos == coinLane) {
                int16_t gain = 1;
                if (feverMode) { coinFeverStreak++; gain = coinFeverStreak; }
                gameScore += gain;
                spawnCoin(now); beepPlay(BEEP_CATCH, 2, now);
              } else {
                if (feverMode) coinFeverStreak = 0;
                beepPlay(BEEP_MISS, 1, now);
              }
            } else if (gameRunning && activeGame == 1 && feverMode && tansanPhase == TANSAN_SHAKE) {
              tansanButtonCount++;
              beepPlay(BEEP_CATCH, 2, now);
            } else if (!gameRunning || gameOver) {
              if (activeGame == 1) exitVerticalMode();
              newTrophyEarned = 0; appMode = MODE_SELECT;
            }
          } else if (appMode == MODE_SANPO_EVENT_CHOICE) {
            resolveEvChoice(now);
          } else if (appMode == MODE_SANPO_EVENT_MASH) {
            evMashCount = min(evMashCount + 1, 200);
            beepPlay(BEEP_SELECT, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_SHOP) {
            resolveEvShopBuy(now);
          } else if (appMode == MODE_SANPO_EVENT_FRUITGAME) {
            if (evFruitVisible && evFruitPlayerPos == evFruitLane) {
              evFruitScore++; spawnEvFruitCoin(now); beepPlay(BEEP_CATCH, 2, now);
            } else beepPlay(BEEP_MISS, 1, now);
          } else if (appMode == MODE_SANPO_EVENT_TRADERQ) {
            if (evTraderChoiceCursor == 0) {
              evTradeOffers[0] = (int8_t)random(15);
              do { evTradeOffers[1] = (int8_t)random(15); }
              while (evTradeOffers[1] == evTradeOffers[0]);
              evTradeCursor = 0;
              appMode = MODE_SANPO_EVENT_TRADE2;
              beepPlay(BEEP_SELECT, 1, now);
            } else {
              resolveEvTraderGreet(now);
            }
          } else if (appMode == MODE_SANPO_EVENT_TRADE2) {
            resolveEvTrade2(now);
          } else if (appMode == MODE_SANPO_EVENT_INEKARI && inekariPhase == 0) {
            inekariPhase    = 1;
            inekariSumAY    = inekariSumAX = inekariSumAZ = 0;
            inekariFrames   = 0;
            inekariSlideEnd = now + (uint32_t)EV_INEKARI_SLIDE_MS;
            beepPlay(BEEP_SELECT, 1, now);
          }
        }
      }  // end else (appMode != MODE_SETUP)
    }
  }

  if (beepIdx >= 0 && now >= beepEnd) beepNext(now);

  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      serialBuf.trim();
      if (serialBuf == "CAP") sendScreenshot();
      else if (serialBuf == "NEWSRESET") {
        newsHeadlineIdx = (uint8_t)random(NUM_HEADLINES);
        newsDay = currentDay; newsUnread = true; saveProgress();
        Serial.println("NEWSRESET OK");
      } else if (serialBuf == "NEWSBONUS") {
        // デバッグ: フィーバーチケット3枚ボーナスの見出し3種からランダムで強制セット
        newsHeadlineIdx = (uint8_t)(NEWS_BONUS_START + random(NEWS_BONUS_COUNT));
        newsDay = currentDay; newsUnread = true; saveProgress();
        Serial.print("NEWSBONUS OK: "); Serial.println(NEWS_HEADLINES[newsHeadlineIdx]);
      } else if (serialBuf == "FARMGROW") {
        if (farmState == 0) {
          auto dt = M5.Rtc.getDateTime();
          farmSeedType = 0; farmPlantYear = dt.date.year;
          farmPlantMonth = dt.date.month; farmPlantDay = dt.date.date;
          farmPlantHour = dt.time.hours; farmState = 1;
        } else if (farmState < 4) farmState++;
        saveProgress();
        static const char* STAGE_NAMES[] = { "（空）", "種", "芽", "花", "実" };
        Serial.print("FARMGROW OK: "); Serial.println(STAGE_NAMES[farmState]);
      } else if (serialBuf.startsWith("SEEDGIVE")) {
        int si = serialBuf.substring(9).toInt();
        if (si >= 0 && si < NUM_SEEDS) {
          seedStock[si] = (uint8_t)min((int)seedStock[si] + 1, 99);
          seedEverGot[si] = true;
          saveProgress();
          Serial.print("SEEDGIVE OK: seed "); Serial.println(si);
        }
      } else if (serialBuf == "TRADERON") {
        traderPresent = true; traderSpawnedDay = currentDay;
        currentTradeOffers[0] = (int8_t)random(15);
        do { currentTradeOffers[1] = (int8_t)random(15); }
        while (currentTradeOffers[1] == currentTradeOffers[0]);
        saveProgress();
        Serial.println("TRADERON OK");
      } else if (serialBuf == "TRADEROFF") {
        traderPresent = false; saveProgress();
        appMode = MODE_OUTSIDE;
        Serial.println("TRADEROFF OK");
      } else if (serialBuf == "BUYERON") {
        buyerPresent = true; buyerForcedOn = true; buyerSpawnedDay = currentDay;
        saveProgress(); Serial.println("BUYERON OK");
      } else if (serialBuf == "BUYEROFF") {
        buyerPresent = false; buyerForcedOn = false;
        if (appMode == MODE_BUYOUT || appMode == MODE_OUTSIDE_BUYER) appMode = MODE_OUTSIDE;
        saveProgress(); Serial.println("BUYEROFF OK");
      } else if (serialBuf == "FEVERTICKET10") {
        feverTickets += 10;
        saveProgress();
        Serial.print("FEVERTICKET10 OK: feverTickets="); Serial.println(feverTickets);
      } else if (serialBuf == "MONEY10000") {
        wallet += 10000;
        saveProgress();
        Serial.print("MONEY10000 OK: wallet="); Serial.println(wallet);
      } else if (serialBuf == "SEASONAUG") {
        debugSeasonMonth = 8; debugSeasonDay = -1;
        debugSeasonForceNight = true; debugSeasonForceDay = false;
        Serial.println("SEASONAUG OK: 8月の夜を強制表示（花火）");
      } else if (serialBuf == "SEASONSEPT") {
        debugSeasonMonth = 9; debugSeasonDay = -1;
        debugSeasonForceNight = true; debugSeasonForceDay = false;
        Serial.println("SEASONSEPT OK: 9月の夜を強制表示（満月・地面が黄色っぽく）");
      } else if (serialBuf == "SEASONXMAS") {
        debugSeasonMonth = 12; debugSeasonDay = 24;
        debugSeasonForceNight = true; debugSeasonForceDay = false;
        Serial.println("SEASONXMAS OK: 12/24の夜を強制表示（雪・サンタ）");
      } else if (serialBuf == "SEASONSNOWDAY") {
        debugSeasonMonth = 12; debugSeasonDay = 10;
        debugSeasonForceNight = true; debugSeasonForceDay = false;
        Serial.println("SEASONSNOWDAY OK: 12月24日以外の雪の夜を強制表示（サンタなし）");
      } else if (serialBuf == "SEASONSAKURA") {
        debugSeasonMonth = 4; debugSeasonDay = -1;
        debugSeasonForceDay = true; debugSeasonForceNight = false;
        Serial.println("SEASONSAKURA OK: 4月の昼を強制表示（桜）");
      } else if (serialBuf == "SEASONHALLOWEEN") {
        debugSeasonMonth = 10; debugSeasonDay = 31;
        debugSeasonForceNight = true; debugSeasonForceDay = false;
        Serial.println("SEASONHALLOWEEN OK: 10/31の夜を強制表示（しまもよう地面・かぼちゃ）");
      } else if (serialBuf == "SEASONRAIN") {
        debugSeasonMonth = 6; debugSeasonDay = -1;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONRAIN OK: 6月の雨の日を強制表示（曇り空・太陽月なし）");
      } else if (serialBuf == "SEASONSETSUBUN") {
        debugSeasonMonth = 2; debugSeasonDay = 3;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONSETSUBUN OK: 2/3を強制表示（屋外に鬼が出現）");
      } else if (serialBuf == "SEASONNEWYEAR") {
        debugSeasonMonth = 1; debugSeasonDay = 1;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONNEWYEAR OK: 1/1を強制表示（部屋にかがみもち）");
      } else if (serialBuf == "SEASONKODOMO") {
        debugSeasonMonth = 5; debugSeasonDay = 5;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONKODOMO OK: 5/5を強制表示（屋外にこいのぼり）");
      } else if (serialBuf == "SEASONHINA") {
        debugSeasonMonth = 3; debugSeasonDay = 3;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONHINA OK: 3/3を強制表示（部屋に桃とおひなさまセット）");
      } else if (serialBuf == "SEASONOFF") {
        debugSeasonMonth = -1; debugSeasonDay = -1;
        debugSeasonForceNight = false; debugSeasonForceDay = false;
        Serial.println("SEASONOFF OK: 季節イベントの強制表示を解除");
      } else if (serialBuf == "ONIRESET") {
        oniRewardYear = 0; oniRewardMonth = 0; oniRewardDay = 0;
        saveProgress();
        Serial.println("ONIRESET OK: 鬼への「最初の1回」判定をリセット（次に話しかけると再度アイテムを貰える）");
      } else if (serialBuf == "ZUKANALL") {
        // デバッグ: ずかんの全項目をコンプリート状態にする（さんぽマップの「？？？」ひみつスポット確認用）
        for (int i = 0; i < NUM_SANPO_SPOTS; i++) { mapUnlocked[i] = true; treasureBits[i] = 0x7F; }
        for (int i = 0; i < NUM_SEEDS; i++) { seedEverGot[i] = true; fruitEverGot[i] = true; }
        for (int i = 0; i < 11; i++) ownedSpray[i] = true;
        for (int i = 0; i < NUM_HATS; i++) ownedHat[i] = true;
        for (int i = 0; i < 8; i++) ownedBody[i] = true;
        for (int i = 0; i < 4; i++) ownedOmamori[i] = true;
        for (int i = 0; i < NUM_FURN_OWN; i++) ownedFurn[i] = true;
        feverUnlocked = true;
        for (int g = 0; g < 4; g++) {
          trophyBronze[g] = trophySilver[g] = trophyGold[g] = true;
          trophyBronzeFever[g] = trophySilverFever[g] = trophyGoldFever[g] = true;
        }
        saveProgress();
        Serial.println("ZUKANALL OK: ずかんを全項目コンプリート状態にしました（さんぽマップに？？？が出現）");
      } else if (serialBuf == "SECRETPLAY") {
        // デバッグ: ？？？ひみつスポットのエンディング演出を即座に再生する
        secretPhase      = 0;
        secretPhaseStart = now;
        secretPhaseEnd   = now + 3000;
        appMode          = MODE_SECRET_ENDING;
        menuVisible      = false;
        Serial.println("SECRETPLAY OK: ？？？のエンディング演出を再生します");
      } else if (serialBuf == "EVENTTEST") {
        // デバッグ: イベントを強制発動（さんぽマップ画面で選んだスポット基準）
        sanpoEventType = pickSanpoEventType(sanpoSpotIdx);
        sanpoTimeRemain = 2000;
        sanpoEndMs = 0xFFFFFFFF;
        sanpoWalkX = W / 2;
        sanpoEventAlertEnd = now + 1500;
        appMode = MODE_SANPO_EVENT_ALERT;
        beepPlay(BEEP_WARN_HI, 1, now);
        Serial.print("EVENTTEST: type="); Serial.println(sanpoEventType);
      } else {
        for (unsigned i = 0; i < NUM_STANDBY_DEBUG_CMDS; i++) {
          if (serialBuf == STANDBY_DEBUG_CMDS[i].name) {
            standbyScene = STANDBY_DEBUG_CMDS[i].scene;
            appMode      = MODE_STANDBY;
            Serial.print(STANDBY_DEBUG_CMDS[i].name); Serial.println(" OK");
            break;
          }
        }
      }
      serialBuf = "";
    } else serialBuf += c;
  }

  // RTC 1秒更新
  if (now - tLastRtcRead >= 1000) {
    auto dt = M5.Rtc.getDateTime();
    currentHour  = (uint8_t)dt.time.hours;
    currentMin   = (uint8_t)dt.time.minutes;
    currentDay   = (uint8_t)dt.date.date;
    currentMonth = (uint8_t)dt.date.month;
    tLastRtcRead = now;
    updateSeasonDailyFlags();
    if (currentHour >= 9 && newsDay != currentDay) {
      newsDay = currentDay; newsHeadlineIdx = (uint8_t)random(NUM_HEADLINES);
      newsUnread = true; saveProgress();
    }
    resetStandbyFlagsIfNewDay();
    if (traderPresent && currentHour < 15 && traderSpawnedDay != currentDay) {
      traderPresent = false;
      if (appMode == MODE_TRADE || appMode == MODE_OUTSIDE_TRADER) appMode = MODE_OUTSIDE;
      saveProgress();
    }
    if (currentHour >= 15 && traderSpawnedDay != currentDay) {
      traderSpawnedDay = currentDay;
      if (!traderPresent) {
        traderPresent = true;
        currentTradeOffers[0] = (int8_t)random(15);
        do { currentTradeOffers[1] = (int8_t)random(15); }
        while (currentTradeOffers[1] == currentTradeOffers[0]);
      }
      saveProgress();
    }
    // 野菜買取マン: 9:00-11:59 登場、12:00以降退場
    if (buyerPresent && !buyerForcedOn && currentHour >= 12) {
      buyerPresent = false;
      if (appMode == MODE_BUYOUT || appMode == MODE_OUTSIDE_BUYER) appMode = MODE_OUTSIDE;
      saveProgress();
    }
    if (!buyerPresent && currentHour >= 9 && currentHour < 12 && buyerSpawnedDay != currentDay) {
      buyerSpawnedDay = currentDay; buyerPresent = true; saveProgress();
    }
    {
      uint32_t nowH = absHours(dt.date.year, dt.date.month, dt.date.date, dt.time.hours);
      if (farmState >= 1 && farmState <= 3) {
        uint32_t plantH  = absHours(farmPlantYear, farmPlantMonth, farmPlantDay, farmPlantHour);
        uint32_t elapsed = (nowH - plantH) + waterBonusH;
        uint8_t  newState = (elapsed >= 24) ? 4 : (elapsed >= 16) ? 3 : (elapsed >= 8) ? 2 : 1;
        if (newState > farmState) { farmState = newState; saveProgress(); }
      }
      soilWet = (lastWateredH != 0 && nowH - lastWateredH < 12);
    }
  }

  // さんぽ中の処理
  if (appMode == MODE_SANPO) {
    uint32_t done = (now >= sanpoEndMs) ? (uint32_t)SANPO_DURATION
                    : (uint32_t)(SANPO_DURATION - (sanpoEndMs - now));
    sanpoWalkX = (int16_t)(-20 + (int32_t)done * (W + 50) / SANPO_DURATION);

    // イベント判定（歩行50%時点で1回のみ）
    if (!sanpoEventTriggered && done >= SANPO_DURATION / 2) {
      sanpoEventTriggered = true;
      float evMult  = (equippedOmamori == 2) ? 2.0f : 1.0f;  // たび：イベント発生率2倍
      int   evChance = min(100, (int)(SANPO_EVENT_CHANCE * evMult));
      if (random(100) < evChance) {
        sanpoEventType     = pickSanpoEventType(sanpoSpotIdx);
        sanpoTimeRemain    = (sanpoEndMs > now) ? (sanpoEndMs - now) : 0;
        sanpoEndMs         = 0xFFFFFFFF;   // タイマー凍結
        sanpoWalkX         = W / 2;        // ペットを画面中央へ
        sanpoEventAlertEnd = now + 1500;
        appMode            = MODE_SANPO_EVENT_ALERT;
        beepPlay(BEEP_WARN_HI, 1, now);
      }
    }

    // さんぽ完了（イベントなし）
    if (now >= sanpoEndMs) {
      int roll = (int)random(100);
      int effTreasureChance = (equippedOmamori == 3) ? TREASURE_CHANCE * 2 : TREASURE_CHANCE;  // しあわせ：たからもの確率2倍
      if (roll < effTreasureChance && treasureBits[sanpoSpotIdx] != 0x7F) {
        uint8_t missing[7]; int mc = 0;
        for (int ti = 0; ti < 7; ti++) if (!((treasureBits[sanpoSpotIdx] >> ti) & 1)) missing[mc++] = (uint8_t)ti;
        if (mc > 0) treasureBits[sanpoSpotIdx] |= (1u << missing[random(mc)]);
        sanpoReward = 0; sanpoGotTreasure = true; sanpoGotSeed = false;
        beepPlay(BEEP_TREASURE, 7, now);
      } else if (roll < effTreasureChance + SEED_CHANCE) {
        sanpoSeedType = (uint8_t)MAP_SEED_IDX[sanpoSpotIdx];
        seedStock[sanpoSeedType] = (uint8_t)min((int)seedStock[sanpoSeedType] + 3, 99);
        seedEverGot[sanpoSeedType] = true;
        sanpoReward = 0; sanpoGotTreasure = false; sanpoGotSeed = true;
        beepPlay(BEEP_CATCH, 2, now);
      } else {
        int r2 = (int)random(100);
        if      (r2 < 40) sanpoReward = random(31, 60);
        else if (r2 < 70) sanpoReward = random(61, 90);
        else if (r2 < 90) sanpoReward = random(91, 120);
        else              sanpoReward = random(121, 150);
        if (equippedOmamori == 0) sanpoReward = (int32_t)(sanpoReward * 1.5f);
        wallet += sanpoReward; sanpoGotTreasure = false; sanpoGotSeed = false;
        beepPlay(BEEP_CATCH, 2, now);
      }
      sanpoResultEnd = now + SANPO_RESULT_MS;
      appMode = isOutside ? MODE_OUTSIDE : MODE_HOME;
      menuVisible = false; saveProgress();
    }
  }

  // ===== Day30: ？？？ひみつスポットのエンディング演出 =====
  if (appMode == MODE_SECRET_ENDING && now >= secretPhaseEnd) {
    if (secretPhase == 0) {
      secretPhase      = 1;             // 暗闇を歩く → ！
      secretPhaseStart = now;
      secretPhaseEnd   = now + 1500;
      beepPlay(BEEP_WARN_HI, 1, now);
    } else if (secretPhase == 1) {
      secretPhase      = 2;             // ！ → 洞窟が明るくなる（じっくり見せる分も含めて少し長め）
      secretPhaseStart = now;
      secretPhaseEnd   = now + 4000;
    } else if (secretPhase == 2) {
      secretPhase      = 3;             // 洞窟披露 → ジャンプして喜ぶ
      secretPhaseStart = now;
      secretPhaseEnd   = now + 2500;
      beepPlay(BEEP_TREASURE, 7, now);
    } else if (secretPhase == 3) {
      secretPhase      = 4;             // ジャンプ → クリア画面
      secretPhaseStart = now;
      secretPhaseEnd   = now + 4000;
    } else {
      if (!secretEndingSeen) {
        secretEndingSeen = true;
        wallet = WALLET_MAX;          // 初回エンディング後、おかねがカンストする
      }
      appMode             = secretReturnToCave ? MODE_SECRET_CAVE : MODE_HOME;
      sanpoSecretSelected = false;
      menuVisible         = false;
      saveProgress();
    }
  }

  // ===== さんぽイベント管理 =====
  if (appMode == MODE_SANPO_EVENT_ALERT && now >= sanpoEventAlertEnd) {
    if (sanpoEventType == EV_BRANCH) {
      evChoiceCursor = 0;
      appMode = MODE_SANPO_EVENT_CHOICE;
    } else if (sanpoEventType == EV_MASH) {
      evMashCount = 0;
      evMashEnd   = now + (uint32_t)EV_MASH_SECS * 1000;
      appMode     = MODE_SANPO_EVENT_MASH;
    } else if (sanpoEventType == EV_SEEDRAIN || sanpoEventType == EV_MONEY_RAIN) {
      evSeedIsMoney = (sanpoEventType == EV_MONEY_RAIN);
      evSeedScore   = 0;
      evSeedPlayerX = (float)(W / 2);
      evSeedEnd     = now + (uint32_t)EV_SEED_SECS * 1000;
      for (int i = 0; i < EV_SEED_NUT_MAX; i++) evSeedNuts[i].active = false;
      spawnEvSeedNut();
      appMode = MODE_SANPO_EVENT_SEED;
    } else if (sanpoEventType == EV_VEG_SHOP || sanpoEventType == EV_MUSHROOM_SHOP ||
               sanpoEventType == EV_FRUIT_SHOP || sanpoEventType == EV_CREPE_SHOP) {
      if (sanpoEventType == EV_VEG_SHOP) {
        evShopItems = EV_SHOP_VEG; evShopCount = 3; evShopTitle = "野菜直売所だ！";
      } else if (sanpoEventType == EV_MUSHROOM_SHOP) {
        evShopItems = EV_SHOP_MUSHROOM; evShopCount = 1; evShopTitle = "きのこやさんだ！";
      } else if (sanpoEventType == EV_FRUIT_SHOP) {
        evShopItems = EV_SHOP_FRUIT; evShopCount = 3; evShopTitle = "フルーツやさんだ！";
      } else {
        evShopItems = EV_SHOP_CREPE; evShopCount = 1; evShopTitle = "クレープが売ってる！";
      }
      evShopCursor = 0;
      appMode = MODE_SANPO_EVENT_SHOP;
    } else if (sanpoEventType == EV_FRUIT_GAME) {
      evFruitPlayerPos = 0;
      evFruitScore     = 0;
      evFruitEnd       = now + (uint32_t)EV_FRUIT_SECS * 1000;
      spawnEvFruitCoin(now);
      appMode = MODE_SANPO_EVENT_FRUITGAME;
    } else if (sanpoEventType == EV_URCHIN) {
      evUrchinPlayerX  = (float)(W / 2);
      evUrchinReward   = 0;
      evUrchinHitFlag  = false;
      evUrchinEndMs    = now + (uint32_t)EV_URCHIN_SECS * 1000;
      evUrchinNextTick = now + 1000;
      for (int i = 0; i < EV_URCHIN_MAX; i++) evUrchins[i].active = false;
      spawnEvUrchin(); spawnEvUrchin();
      appMode = MODE_SANPO_EVENT_URCHIN;
    } else if (sanpoEventType == EV_TRADER_Q) {
      evTraderChoiceCursor = 0;
      appMode = MODE_SANPO_EVENT_TRADERQ;
    } else if (sanpoEventType == EV_HARVEST_GOD) {
      harvestBonusActive = true;
      snprintf(evResultText, sizeof(evResultText), "つぎのしゅうかくが 2ばいに！");
      evResultColor = 0x07E0;
      evResultEnd   = now + 2500;
      saveProgress();
      appMode = MODE_SANPO_EVENT_RESULT;
    } else if (sanpoEventType == EV_FEVER_TICKET) {
      feverTickets++;
      snprintf(evResultText, sizeof(evResultText), "フィーバーチケットを ひろった！");
      evResultColor = 0xFFE0;
      evResultEnd   = now + 2500;
      saveProgress();
      appMode = MODE_SANPO_EVENT_RESULT;
    } else {  // EV_INEKARI
      inekariPhase = 0;
      appMode      = MODE_SANPO_EVENT_INEKARI;
    }
    beepPlay(BEEP_SELECT, 1, now);
  }
  if (appMode == MODE_SANPO_EVENT_FRUITGAME) {
    if (!evFruitVisible || now >= evFruitExpire) spawnEvFruitCoin(now);
    if (now >= evFruitEnd) resolveEvFruitGame(now);
  }
  if (appMode == MODE_SANPO_EVENT_URCHIN) {
    updateEvUrchin(now);
  }
  if (appMode == MODE_SANPO_EVENT_MASH && now >= evMashEnd) {
    resolveEvMash(now);
  }
  if (appMode == MODE_SANPO_EVENT_SEED) {
    float ax = 0, ay = 0, az = 0;
    M5.Imu.getAccel(&ax, &ay, &az);
    const float DEAD = 0.12f, SPEED = 11.5f;
    if      (ay >  DEAD) evSeedPlayerX += (ay - DEAD) * SPEED;
    else if (ay < -DEAD) evSeedPlayerX += (ay + DEAD) * SPEED;
    evSeedPlayerX = constrain(evSeedPlayerX, 20.0f, (float)(W - 20));
    updateEvSeedNuts(now);
    if (now >= evSeedEnd) resolveEvSeed(now);
  }
  if (appMode == MODE_SANPO_EVENT_INEKARI && inekariPhase == 1) {
    float ax = 0, ay = 0, az = 0;
    M5.Imu.getAccel(&ax, &ay, &az);
    inekariSumAY += fabsf(ay);
    inekariSumAX += fabsf(ax);
    inekariSumAZ += fabsf(az - 1.0f);
    inekariFrames++;
    if (now >= inekariSlideEnd) resolveEvInekari(now);
  }
  if (appMode == MODE_SANPO_EVENT_RESULT && now >= evResultEnd) {
    sanpoEndMs = now + sanpoTimeRemain;
    appMode    = MODE_SANPO;
  }

  // さんぽパワー 1分ごと加算
  if (appMode != MODE_SANPO && sanpoPower < SANPO_POWER_MAX && now - tLastPowerUp >= 60000) {
    sanpoPower++; tLastPowerUp = now; savePower();
  }

  // 振り検知 → 目まい（さんぽ中・イベント中は無効）
  {
    bool isSanpoMode = (appMode == MODE_SANPO ||
                        appMode == MODE_SANPO_EVENT_ALERT  ||
                        appMode == MODE_SANPO_EVENT_CHOICE ||
                        appMode == MODE_SANPO_EVENT_MASH   ||
                        appMode == MODE_SANPO_EVENT_SEED   ||
                        appMode == MODE_SANPO_EVENT_INEKARI ||
                        appMode == MODE_SANPO_EVENT_RESULT);
    static int16_t shakeEnergy = 0;
    float ax, ay, az;
    M5.Imu.getAccel(&ax, &ay, &az);
    float mag2 = ax * ax + ay * ay + az * az;
    if (mag2 > 6.0f) shakeEnergy = min(30, (int)shakeEnergy + 3);
    else if (shakeEnergy > 0) shakeEnergy--;
    if (shakeEnergy >= 20 && !isOutside && !menuVisible && !petDizzy && !isSanpoMode) {
      petDizzy = true; dizzyEnd = now + 3500;
      currentSpeech = "ウワワワワ"; speechEnd = dizzyEnd;
      shakeEnergy = 0; beepPlay(BEEP_WARN_HI, 1, now);
    }
  }
  if (petDizzy && now >= dizzyEnd) petDizzy = false;

  if (!petDizzy) updateMovement(now);
  updateGame(now);
  updateTansan(now);
  updateHarvest(now);
  updateOhana(now);
  if (now - tLastAnim > 400) { animF = (animF + 1) & 3; tLastAnim = now; }
  if (wallet > WALLET_MAX) wallet = WALLET_MAX;

  redraw(now);
  delay(20);
}
