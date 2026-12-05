// HelloSos — 練習用のいちばん小さい Quest mod
// やることは1つだけ: 読み込まれたときにログを1行出す。
// フック / UI / 設定 / 曲の読み込み は一切しない (壊れにくくするため)。
//
// 書き方は scotland2 v0.1.7 (sc2ad/scotland2) の shared/modloader.h に
// 合わせたもの。2026-12-05 にヘッダ全文を確認した:
//   - CModInfo は { const char* id; const char* version; uint64_t version_long; }
//   - modloader::ModInfo や MOD_EXTERN_FUNC はこの版には無い
//   - setup / load は extern "C" で公開する (ローダーが名前で探す)
#include "scotland2/shared/modloader.h"

#include <android/log.h>

// ID / VERSION は CMakeLists.txt から予備の定義が渡される。
#ifndef ID
#define ID "hellosos"
#endif
#ifndef VERSION
#define VERSION "0.1.0"
#endif

extern "C" void setup(CModInfo* info) {
    info->id = ID;
    info->version = VERSION;
    info->version_long = 0;
}

static void logLoaded() {
    __android_log_print(ANDROID_LOG_INFO, "HelloSos",
                        "[HelloSos] HelloSos loaded! 練習modが読み込まれたよ");
}

// ローダーが load と late_load のどちらを呼んでもログが出るように、
// 両方を用意する (両方呼ばれたら2行出るだけで、害はない)。
extern "C" void load() { logLoaded(); }
extern "C" void late_load() { logLoaded(); }
