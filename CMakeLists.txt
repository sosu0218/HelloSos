# HelloSos — CMakeLists.txt
# 対象: Beat Saber 1.40.8_7379 / Quest (Android, arm64) / C++20
# 成果物: libhellosos.so
#
# 2026-12-05 修正: 依存を scotland2 だけに減らしたので、
# extern/cmake.cmake (依存側の CMake を全部巻き込む仕組み) は使わない。
# 理由: それ経由で paper2 / fmt のビルドが走り、fmt/base.h が
# 見つからず失敗したため。ヘッダは extern/includes だけを見る。

cmake_minimum_required(VERSION 3.21)
project(hellosos)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED MOD_ID)
    set(MOD_ID "hellosos")
endif()
if(NOT DEFINED MOD_VERSION)
    set(MOD_VERSION "0.1.0")
endif()

add_library(hellosos SHARED
    src/main.cpp
)

target_compile_definitions(hellosos PRIVATE
    ID="${MOD_ID}"
    VERSION="${MOD_VERSION}"
)

target_include_directories(hellosos PRIVATE
    include
    ${CMAKE_CURRENT_SOURCE_DIR}/extern/includes
)

# Android 標準のログ (logcat) 用ライブラリだけリンクする。
target_link_libraries(hellosos PRIVATE log)

# 出力名を libhellosos.so にする (mod.json の modFiles と一致させる)。
set_target_properties(hellosos PROPERTIES
    OUTPUT_NAME "hellosos"
    PREFIX "lib"
    SUFFIX ".so"
)
