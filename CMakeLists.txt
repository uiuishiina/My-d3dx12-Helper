cmake_minimum_required(VERSION 3.20)

# ==================================================
# Projekct設定
# ==================================================

project(My-d3dx12-Helper
    VERSION 0.1.0
    DESCRIPTION "D3D12 helper compatibility layer"
    LANGUAGES CXX
)

# ==================================================
# Library Definition
# ヘッダーオンリーのライブラリとして定義する。
# 利用側には d3dx12::compat というターゲット名を公開する。
# ==================================================

add_library(d3dx12_compat INTERFACE)
add_library(d3dx12::compat ALIAS d3dx12_compat)

# ==================================================
# C++17以上の利用を要求
# ==================================================

target_compile_features(d3dx12_compat
    INTERFACE cxx_std_17
)

# ==================================================
# Helper Selection
# 公式版と自作版のどちらを利用するか選択する。
#
# AUTO:
#   公式ヘッダーが存在すれば公式版を使用する。
#   存在しなければ自作版を使用する。
#
# OFFICIAL:
#   公式版を強制使用する。
#   公式ヘッダーが存在しなければエラーにする。
#
# CUSTOM:
#   自作の互換ヘッダーを強制使用する。
#
# 注意:
#   ここで判定するのは Windows SDK の有無ではなく、
#   リポジトリ内に取得済みの公式ヘッダーが存在するかどうか。
# ==================================================

# ==================================================
# 定義
# ==================================================

# 利用指定定義
set(D3DX12_COMPAT_MODE "AUTO" CACHE STRING
    "Select d3dx12 helper: AUTO, OFFICIAL, or CUSTOM"
)

# CMake GUI で選択肢を表示するための設定
set_property(CACHE D3DX12_COMPAT_MODE PROPERTY STRINGS
    AUTO
    OFFICIAL
    CUSTOM
)

# 公式版パス定義
set(D3DX12_UPSTREAM_INCLUDE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Official"
)

# 自作版パス定義
set(D3DX12_CUSTOM_INCLUDE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Custom"
)

# ==================================================
# 判定
# ==================================================

# 公式版エントリーヘッダー確認
# [ D3DX12_OFFICIAL_AVAILABLE ] に 結果保存
if(EXISTS "${D3DX12_UPSTREAM_INCLUDE_DIR}/d3dx12.h")
    set(D3DX12_OFFICIAL_AVAILABLE TRUE)
else()
    set(D3DX12_OFFICIAL_AVAILABLE FALSE)
endif()

# 指定されたモードに応じてインクルード先決定
if(D3DX12_COMPAT_MODE STREQUAL "AUTO")

    # 公式版を優先し、見つからない場合は自作版を使用する。
    if(D3DX12_OFFICIAL_AVAILABLE)
        set(D3DX12_SELECTED_INCLUDE_DIR
            "${D3DX12_UPSTREAM_INCLUDE_DIR}"
        )
        message(STATUS "d3dx12: Using official upstream helper")
    else()
        set(D3DX12_SELECTED_INCLUDE_DIR
            "${D3DX12_CUSTOM_INCLUDE_DIR}"
        )
        message(STATUS "d3dx12: Using custom compatibility helper")
    endif()

elseif(D3DX12_COMPAT_MODE STREQUAL "OFFICIAL")

    # 公式版を明示的に要求しているため、
    # 存在しない場合は自作版へフォールバックせずエラーにする。
    if(NOT D3DX12_OFFICIAL_AVAILABLE)
        message(FATAL_ERROR
            "D3DX12_COMPAT_MODE is OFFICIAL, but "
            "upstream/include/directx/d3dx12.h was not found."
        )
    endif()

    set(D3DX12_SELECTED_INCLUDE_DIR
        "${D3DX12_UPSTREAM_INCLUDE_DIR}"
    )
    message(STATUS "d3dx12: Using official upstream helper")

elseif(D3DX12_COMPAT_MODE STREQUAL "CUSTOM")

    # 自作版を明示的に選択する。
    set(D3DX12_SELECTED_INCLUDE_DIR
        "${D3DX12_CUSTOM_INCLUDE_DIR}"
    )
    message(STATUS "d3dx12: Using custom compatibility helper")

else()

    # 未定義のモード名を指定した場合は設定ミスとして扱う。
    message(FATAL_ERROR
        "Invalid D3DX12_COMPAT_MODE: ${D3DX12_COMPAT_MODE}. "
        "Valid values are AUTO, OFFICIAL, CUSTOM."
    )

endif()

# 選択されたヘッダーのディレクトリだけを利用側に公開する。
# 公式版と自作版の両方を登録しないことで、
# 同名ヘッダーの意図しない選択を防ぐ。
target_include_directories(d3dx12_compat
    INTERFACE
        "${D3DX12_SELECTED_INCLUDE_DIR}"
)

# ==================================================
# Compile Tests
# オプションを有効にした場合のみテスト用実行ファイルを作成する。
# ==================================================

option(
    D3DX12_COMPAT_BUILD_TESTS
    "Build d3dx12 compatibility compile tests"
    OFF
)

if(D3DX12_COMPAT_BUILD_TESTS)

    enable_testing()

    add_executable(d3dx12_compat_compile_test
        tests/tests.cpp
    )

    target_link_libraries(d3dx12_compat_compile_test
        PRIVATE
            d3dx12::compat
    )

    # MSVC では実際にインクルードされたヘッダーのパスを表示する。
    if(MSVC)
        target_compile_options(d3dx12_compat_compile_test
            PRIVATE /showIncludes
        )
    endif()

    add_test(
        NAME d3dx12_compat_compile_test
        COMMAND d3dx12_compat_compile_test
    )

endif()