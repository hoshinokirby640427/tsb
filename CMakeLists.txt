cmake_minimum_required(VERSION 3.22)
project(TSBProject VERSION 1.0)

# --- 1. ビルドタイプによる分岐設定 ---
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug) # デフォルトをDebugに
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g -O0 -Wall)
    add_definitions(-DDEBUG_MODE)
else()
    add_compile_options(-O3)
endif()

# --- 2. ソースファイルの収集（再帰的） ---
file(GLOB_RECURSE LIB_SOURCES "src/*.cpp")
file(GLOB_RECURSE APP_SOURCES "app/*.cpp")

# --- 3. ライブラリの作成 ---
add_library(tsb_lib ${LIB_SOURCES})

# 公開ヘッダーの場所を指定（再利用時に重要）
# INTERFACE: このライブラリを使う側にもこのパスを継承させる
target_include_directories(tsb_lib PUBLIC include)

# --- 4. 実行ファイルの作成 ---
add_executable(tsb ${APP_SOURCES})
target_link_libraries(tsb PRIVATE tsb_lib)

# --- 5. 出力先の整理 ---
set(OUT_DIR "${PROJECT_BINARY_DIR}/${CMAKE_BUILD_TYPE}")
set_target_properties(tsb PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${OUT_DIR}/bin")
set_target_properties(tsb_lib PROPERTIES ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib")
