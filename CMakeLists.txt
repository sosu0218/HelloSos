# HelloSos — CMakeLists.txt
# 対象: Beat Saber 1.40.8_7379 / Quest (Android, arm64) / C++20
# 成果物: libhellosos.so
#
# 前提: 先に `qpm restore` を実行し、extern/ が生成されていること。
# 未確認: QPM の版によって extern/ の中身や生成される cmake ファイル名が
#   違う場合がある。最初のクラウドビルドでエラーが出たら、そのログを
#   持ち帰ってここを直す (それが今回の練習の目的の1つ)。

cmake_minimum_required(VERSION 3.21)
project(hellosos)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# qpm restore が生成する定義ファイルがあれば取り込む (名前は版で違うため両方見る)。
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/qpm_defines.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/qpm_defines.cmake")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/cmake.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/extern/cmake.cmake")
endif()

# ID / VERSION の予備定義 (生成ファイルが無い場合でもビルドが通るように)。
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

# 依存ライブラリのリンク:
# - extern 側が CMake ターゲット (beatsaber-hook) を用意している場合はそれを使う。
# - 用意していない場合は extern/libs/ の .so を直接リンクする。
if(TARGET beatsaber-hook)
    target_link_libraries(hellosos PRIVATE beatsaber-hook)
else()
    file(GLOB HELLOSOS_EXTERN_LIBS "${CMAKE_CURRENT_SOURCE_DIR}/extern/libs/*.so")
    if(HELLOSOS_EXTERN_LIBS)
        target_link_libraries(hellosos PRIVATE ${HELLOSOS_EXTERN_LIBS})
    endif()
endif()

# 出力名を libhellosos.so にする (mod.json の modFiles と一致させる)。
set_target_properties(hellosos PROPERTIES
    OUTPUT_NAME "hellosos"
    PREFIX "lib"
    SUFFIX ".so"
)
