// HelloSos — 練習用のいちばん小さい Quest mod
// やることは1つだけ: 読み込まれたときにログを1行出す。
// フック / UI / 設定 / 曲の読み込み は一切しない (壊れにくくするため)。
//
// 2026-12-05 修正: beatsaber-hook / paper2 のロガーは fmt という部品が
// 必要で、クラウドビルドで `fmt/base.h` が見つからず失敗した。
// そこで依存を scotland2 だけに減らし、ログは Android 標準の
// __android_log_print (logcat に出る) で出すようにした。
#include "modloader/shared/modloader.hpp"

#include <android/log.h>

// ID / VERSION は CMakeLists.txt から予備の定義が渡される。
#ifndef ID
#define ID "hellosos"
#endif
#ifndef VERSION
#define VERSION "0.1.0"
#endif

ModInfo modInfo = {ID, VERSION, 0};

extern "C" void setup(ModInfo& info) {
    info.id = ID;
    info.version = VERSION;
    modInfo = info;
}

extern "C" void load() {
    __android_log_print(ANDROID_LOG_INFO, "HelloSos",
                        "[HelloSos] HelloSos loaded! 練習modが読み込まれたよ");
}
