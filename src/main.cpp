// HelloSos — 練習用のいちばん小さい Quest mod
// やることは1つだけ: 読み込まれたときにログを1行出す。
// フック / UI / 設定 / 曲の読み込み は一切しない (壊れにくくするため)。
//
// 2026-12-05 修正2: 依存を scotland2 だけに減らしたら、今度は
// `modloader/shared/modloader.hpp` が無いと言われた。そのヘッダは
// scotland2 には入っていない (昔の modloader 部品のものだった)。
// そこで、実際に動いているテンプレート (Lauriethefish/quest-mod-template)
// と同じ scotland2 純正の書き方に変えた:
//   - #include "scotland2/shared/modloader.h"
//   - setup は CModInfo* を受け取る形
// ログは Android 標準の __android_log_print (logcat) で出す。
#include "scotland2/shared/modloader.h"

#include <android/log.h>

// ID / VERSION は CMakeLists.txt から予備の定義が渡される。
#ifndef ID
#define ID "hellosos"
#endif
#ifndef VERSION
#define VERSION "0.1.0"
#endif

static modloader::ModInfo modInfo{ID, VERSION, 0};

MOD_EXTERN_FUNC void setup(CModInfo* info) noexcept {
    *info = modInfo.to_c();
}

static void logLoaded() {
    __android_log_print(ANDROID_LOG_INFO, "HelloSos",
                        "[HelloSos] HelloSos loaded! 練習modが読み込まれたよ");
}

// ローダーが load と late_load のどちらを呼んでもログが出るように、
// 両方を用意する (両方呼ばれたら2行出るだけで、害はない)。
MOD_EXTERN_FUNC void load() noexcept { logLoaded(); }
MOD_EXTERN_FUNC void late_load() noexcept { logLoaded(); }
