# ヘンタイ・プリズン（Hentai Prison）· Mac ネイティブ移植

[简体中文](README.md) | **日本語** | [English](README.en.md)

Qruppo『ヘンタイ・プリズン』（Hentai Prison、Artemis Engine）を、Apple Silicon でネイティブ動作する macOS アプリにする移植です。arm64 命令・ANGLE Metal 描画・CoreAudio AudioUnit 音声出力で動作し、Wine・CrossOver・Rosetta は使いません。

エンジン基盤は [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat) です。10 分割 `pf6` マウント、82 本の PC/DX11/モバイルシェーダー変換、RFT3 外字フォント＋TTF 混在描画、Theora `.ogv`＋`_m.ogv` アルファマスク合成、WMV3/WMAPro 動画再生、PC 版セーブ（`BOWX`/`BOWG`/`BOWS`）および BGM/SE 復帰付き `ARCV v2` セーブ、全 CG ホワイトリスト解放（v1.0.2 補完＋自動バックアップ付き）、そして Objective-C++/AppKit ネイティブシェルを統合しています。

このリポジトリには**ゲームファイルや抽出アイコンは一切含まれていません**。正規版をご自身で購入のうえご利用ください。ビルド・実行時はお手元のゲームフォルダを読み取り専用でマウントし、元のファイルは変更しません。

> 非公式の移植です。Qruppo および各販売元とは関係ありません。

## テスト環境

| 項目 | バージョン |
|---|---|
| 機種 | Apple M1 Pro（MacBook Pro 16 インチ） |
| OS | macOS 27.2.1（26B131） |
| Xcode | 27.2（27B52）、Apple clang 21.0.0 |
| Homebrew（ビルドツールのみ） | cmake 4.5.1、ninja 1.13.2 |

## テスト済みのゲーム

『ヘンタイ・プリズン』v1.0.2（1600×900、10 巻 `pf6`、ASF/WMV 動画 9 本、`.ogv` アニメ 31 本）。

| ファイル | SHA-256 |
|---|---|
| `HENPRI.pfs` | `51fa802b3c33a61a428c3edd941c6de2483e73ea52ae60028bc1c27d3e27d18f` |

## 必要なもの

- Xcode（または Xcode Command Line Tools）
- Homebrew：`brew install cmake ninja`
- `/Applications` に ANGLE 内蔵アプリ（Chrome / Edge / Electron アプリ）があること、または `ANGLE_LIB_DIR` を指定
- 初回ビルド時のネットワーク接続（FFmpeg 7.1.1 ソースと Khronos ヘッダー取得）

## ビルド

```sh
GAME_DIR="/path/to/HentaiPrison/game" ./scripts/pipeline.sh
```

- 環境チェック・FFmpeg 静的ビルド・39 項目の回帰テスト＋実アセット監査・`~/Applications/Hentai Prison.app` のアトミック署名インストール・検証までを自動実行します（既存の同名アプリは `~/.Trash` へ退避）。出力先は `APP_OUT_DIR` で変更できます。

## 実行

- 初回起動時、`~/Projects/Gal/HentaiPrison/game` にゲームが見つからなければフォルダ選択ダイアログが開きます。
- セーブ・設定・自動バックアップ・ログ：`~/Library/Application Support/Hentai Prison/`（`HENPRI_HOME` で分離テスト可能）。
- ProMotion 120Hz 画面では既定で 60fps 固定、Retina 環境では自動 2× スーパーサンプリング描画（`1600×900 → 3200×1800` FBO＋200% HiDPI フォント、切替時もタイプライター進行を保持）、ノッチ回避フルスクリーン（`⌃⌘F`、ゲーム内設定・`iarsys64` 解像度変更と双方向同期）、ロスレススクリーンショット（`⌘S` → `~/Pictures/Hentai Prison/`）に対応。
- ゲーム内キーは Qruppo の `advkey.def` に準拠（`Esc` と `Backspace` を独立処理、Enter/`Z`、`Space`、`A`/`S`/`R`/`V`/`W`、`Ctrl`、`F1`–`F12`）。

## クレジット & ライセンス

- [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat)、ANGLE（Google）、FFmpeg、Lua 5.1（PUC-Rio）、stb（Sean Barrett）、bc7enc/bc7decomp（Richard Geldreich, Jr.）
- ライセンス：[GPL-3.0-or-later](LICENSE)（上流準拠）。サードパーティ表記は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) を参照してください。ゲーム本体は対象外です。
