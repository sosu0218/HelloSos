// HelloSos — 練習用のいちばん小さい Quest mod
// やることは1つだけ: 読み込まれたときにログを1行出す。
// フック / UI / 設定 / 曲の読み込み は一切しない (壊れにくくするため)。
#include "beatsaber-hook/shared/utils/il2cpp-functions.hpp"
#include "beatsaber-hook/shared/utils/logging.hpp"
#include "modloader/shared/modloader.hpp"

// ID / VERSION は、qpm restore が作る定義 (qpm_defines.cmake など) から
// 来る想定。無い環境でも通るように、CMakeLists.txt 側でも予備の定義を渡す。
#ifndef ID
#define ID "hellosos"
#endif
#ifndef VERSION
#define VERSION "0.1.0"
#endif

ModInfo modInfo = {ID, VERSION, 0};

Logger& getLogger() {
    static Logger* logger = new Logger(modInfo);
    return *logger;
}

extern "C" void setup(ModInfo& info) {
    info.id = ID;
    info.version = VERSION;
    modInfo = info;
}

extern "C" void load() {
    il2cpp_functions::Init();
    getLogger().info("[HelloSos] HelloSos loaded! 練習modが読み込まれたよ");
}
