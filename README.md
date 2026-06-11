# 環境変数のビルド時設定サンプル

## 概要

このプロジェクトは、CMakeの `target_compile_definitions` を使用したコンパイル定義の **環境変数によるビルド時設定** を実現するサンプルです。

共有ライブラリ（libA）をビルドし、その後複数のアプリケーション（appA, appB）がそれを参照してビルドする際、各アプリケーションの環境変数に基づいて異なるIPアドレスをコンパイル時に埋め込むことができます。

## プロジェクト構成

```
.
├── libA/                 # 共有ライブラリ
│   ├── CMakeLists.txt
│   ├── libAConfig.cmake.in
│   ├── include/libA/
│   │   └── liba.hpp
│   └── src/
│       └── liba.cpp
├── appA/                 # アプリケーションA
│   ├── CMakeLists.txt
│   └── main.cpp
├── appB/                 # アプリケーションB
│   ├── CMakeLists.txt
│   └── main.cpp
└── install/              # libA のインストール先
    ├── include/
    └── lib/
```

## 特徴

- **libA**: `TARGET_IP_ADDRESS` マクロを使用する共有ライブラリ。`libAConfig.cmake.in` で環境変数を読み込み、リンク時に `INTERFACE` として伝播します。
- **appA/B**: `find_package(libA)` を使用してライブラリを参照。アプリケーションコードは一切変更する必要がありません。ビルド時に環境変数 `TARGET_IP_ADDRESS` の値が自動的に埋め込まれます。

## ビルド手順

### 1. libA をビルド・インストール

```bash
cd libA/build
cmake ..
make
make install
```

### 2. appA をビルド・実行

```bash
cd appA/build
TARGET_IP_ADDRESS=0.0.0.0 cmake ..
make
./appA
# 出力: Failed to connect to 0.0.0.0
```

### 3. appB をビルド・実行

```bash
cd appB/build
TARGET_IP_ADDRESS=localhost cmake ..
make
./appB
# 出力: Connected to localhost
```

## 環境変数

| 環境変数 | 説明 | デフォルト値 |
|----------|------|--------------|
| `TARGET_IP_ADDRESS` | libA が接続先として使用する IP アドレス | `127.0.0.1` |

## 技術的詳細

### 環境変数によるビルド時設定の仕組み

1. **libA のビルド時**: `libA.cpp` のコンパイルに必要なため、ダミー値 `127.0.0.1` を `PRIVATE` で定義します。

2. **Config.cmake の生成**: `libAConfig.cmake.in` で環境変数 `TARGET_IP_ADDRESS` を読み込み、`libA::libA` ターゲットに `INTERFACE` コンパイル定義として追加します。

   ```cmake
   if(DEFINED ENV{TARGET_IP_ADDRESS})
       target_compile_definitions(libA::libA INTERFACE "TARGET_IP_ADDRESS=\"$ENV{TARGET_IP_ADDRESS}\"")
   else()
       target_compile_definitions(libA::libA INTERFACE "TARGET_IP_ADDRESS=\"127.0.0.1\"")
   endif()
   ```

3. **アプリケーションのビルド時**: `find_package(libA)` で `libAConfig.cmake` が読み込まれ、リンク時に `TARGET_IP_ADDRESS` がアプリのコンパイルに伝播されます。`main.cpp` のコンパイル時に `liba.hpp` の `#ifdef TARGET_IP_ADDRESS` が正しく解決され、アプリケーション独自の値が埋め込まれます。

### なぜこれが必要か

- libA をビルドしたコンテナ（ContainerA）と、appA/appB をビルドするコンテナ（ContainerB, ContainerC）は別の環境です。
- libA をビルドする時点では、appA/appB の接続先は不明です。
- `INTERFACE` コンパイル定義を使うことで、ライブラリのビルド時ではなく、アプリケーションのビルド時に値を確定させることができます。

## 使用例

```cpp
// libA/include/libA/liba.hpp
#ifndef TARGET_IP_ADDRESS
#error "TARGET_IP_ADDRESS is not defined. Please define it in the build system."
#endif

namespace libA {
class LibA {
public:
    bool Connect();
private:
    std::string ip_address_ = TARGET_IP_ADDRESS; // コンパイル時に埋め込まれる
};
}
```

```cpp
// appA/main.cpp (変更不要)
#include <libA/liba.hpp>

int main() {
    libA::LibA libA;
    if (libA.Connect()) {
        std::cout << "Connection successful!" << std::endl;
    }
    return 0;
}
```

## 要件

- CMake 3.14 以上
- C++17 以上

## ライセンス

（必要に応じて追加）
