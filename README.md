# Hentai Prison · Mac 原生移植

**简体中文** | [日本語](README.ja.md) | [English](README.en.md)

把 Qruppo《Hentai Prison》（日文原名『ヘンタイ・プリズン』，Artemis 引擎）做成在 Apple Silicon 上原生运行的 macOS 应用：arm64 指令，OpenGL ES 经 ANGLE 转到 Metal，音频走 CoreAudio AudioUnit，不经过 Wine、CrossOver 或 Rosetta。

引擎底座来自 [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat)。本仓库在其上补齐了 10 卷 `pf6` 分卷链、82 个 PC/DX11/移动端着色器转译、RFT3 外字点阵字体与 TTF 混排、Theora `.ogv` + `_m.ogv` 灰度遮罩合成、WMV3/WMAPro 影片解码、原生 PC 存档（`BOWX`/`BOWG`/`BOWS`）与 `ARCV v2`（含 BGM/SE 恢复）读写、白名单全 CG 解锁（含 v1.0.2 补全与自动备份），以及原生 Objective-C++/AppKit 外壳（简体中文菜单、ProMotion 60 帧节拍、刘海屏全屏避让与游戏内全屏/分辨率桥接）。

本仓库**不含任何游戏文件或提取出的游戏图标**，请自行购买正版游戏。构建和运行时只原位只读挂载您自己的游戏目录，不会修改原目录，也不会把游戏资源包复制进应用。

> 这是非官方移植，与 Qruppo 或任何发行方无关。

## 原理

- `artemis_core`、Lua 5.1.5 和最小化裁剪的 FFmpeg 7.1.1（仅保留游戏用到的 WMV3 / WMAv2 / WMAPro / Ogg Theora / Vorbis / Opus 等解码器）在构建期从官方源码静态编译成 arm64，链接进同一个原生 Mach-O 可执行文件，不链接 `/opt/homebrew` 或 `/usr/local` 下的动态库。
- OpenGL ES 由 ANGLE 的 Metal 后端提供。构建脚本从本机已安装的 Chrome、Edge 或任一 Electron 应用里提取 arm64 版的 `libEGL.dylib` 和 `libGLESv2.dylib`（BSD 许可证）放入应用包内签名。
- 应用原位只读挂载游戏的 `HENPRI.pfs` 及分卷（`.000`/`.010`–`.014`/`.020`/`.060`/`.061`）。存档、设置、备份和日志统一放在 `~/Library/Application Support/Hentai Prison/`。

## 测试环境

| 项目 | 版本 |
|---|---|
| 机型 | Apple M1 Pro（MacBook Pro 16 英寸） |
| 系统 | macOS 27.2.1（26B131） |
| Xcode | 27.2（27B52），Apple clang 21.0.0 |
| Homebrew（仅构建工具） | cmake 4.5.1、ninja 1.13.2 |

**系统要求**：Apple Silicon Mac，Xcode 命令行工具或完整 Xcode。只在上述环境中完整构建和测试过；生成的应用声明最低系统为 macOS 14.0，但在更早系统上未实测。

## 已测试的游戏版本

《Hentai Prison》（`HENPRI` v1.0.2，1600×900 舞台，10 卷 `pf6` 分卷链，9 段 ASF/WMV 影片，31 段 `.ogv` 动画）。

| 文件 | SHA-256 |
|---|---|
| `HENPRI.pfs` | `51fa802b3c33a61a428c3edd941c6de2483e73ea52ae60028bc1c27d3e27d18f` |

哈希对不上不代表不能用，只说明那个版本没有测试过。

## 依赖

- Xcode（或 Xcode Command Line Tools，自带 `clang++`、`python3`、`iconutil`、`codesign`）
- Homebrew：`brew install cmake ninja`
- `/Applications` 下装有任一内置 ANGLE 的应用：Google Chrome、Microsoft Edge，或 Electron 应用（如 Visual Studio Code、Discord、Slack）。也可以设置 `ANGLE_LIB_DIR` 指向含 `libEGL.dylib` 和 `libGLESv2.dylib` 的目录（`ANGLE_RESTAGE=1` 强制重新提取）。
- 网络：首次构建会下载 FFmpeg 7.1.1 官方源码包（校验 SHA-256）和 Khronos GLES/EGL 头文件。

## 构建

```sh
GAME_DIR="/path/to/HentaiPrison/game" ./scripts/pipeline.sh
```

- 默认依次执行 6 阶段可断点续跑流水线（环境检查 → 静态 FFmpeg → 39 项引擎回归与离屏实包审计 → 原子打包验签 `~/Applications/Hentai Prison.app` → 产物校验）；若目标位置已有同名应用，会先移入 `~/.Trash` 留作回滚副本。想改输出目录可设置 `APP_OUT_DIR`。
- 常用参数：
  - `./scripts/pipeline.sh --force`：清空阶段断点（保留 `stage/ffmpeg` 与 `stage/angle` 缓存）重跑；
  - `./scripts/pipeline.sh --from 4`：从第 4 阶段（构建安装 `.app`）起续跑。
- 若您希望自定义应用图标，可将自备的 `AppIcon.icns` 放入 `resources/AppIcon.icns`；未提供时构建脚本会自动生成替用图标。

## 运行

- 首次启动若未在默认路径（`~/Projects/Gal/HentaiPrison/game`）找到游戏，会弹出中文面板让您选择含 `HENPRI.pfs` 的游戏目录，之后自动记住位置。
- 存档、设置、自动备份与日志：`~/Library/Application Support/Hentai Prison/`（`savedata/`、`Backups/`、`Logs/engine.log`）。原生支持读取 PC 版 `BOWX`/`BOWG`/`BOWS` 存档与 `ARCV v2` 存档（含 PNG 缩略图与 BGM/SE 恢复）。
- 高刷新率屏幕（如 120 Hz ProMotion）默认锁稳 60 FPS，60 Hz 屏幕走硬件垂直同步；Retina 屏自动启用分档 2× 超采样渲染（`1600×900 → 3200×1800` 离屏 FBO + 200% HiDPI 字体光栅化，跨倍率切换保留打字机进度，无需额外菜单开关）；支持通过 `HENPRI_HOME` 环境变量做完全隔离测试。
- 菜单栏（简体中文）：
  - 「Hentai Prison」：导入 PC 版存档（先自动 ZIP 备份）、一键解锁全 CG（从游戏目录 `_saves/全CG存档/saveg.dat` 按白名单仅合并 `g.script` 并补齐 v1.0.2 图鉴条目，先刷盘并备份当前存档，绝不覆盖进度槽与语言设置）、备份当前存档、打开存档目录、查看运行日志、重新选择游戏目录
  - 「编辑」：标准撤销/剪切/拷贝/粘贴/全选
  - 「显示」：唯一全屏幕入口（`⌃⌘F`，刘海屏避让并与游戏内设置及 `iarsys64` 窗口尺寸切换双向同步）、限 60 帧开关、窗口尺寸预设、无损截图（`⌘S`，存至 `~/Pictures/Hentai Prison/`）
- 局内快捷键对齐 Qruppo `advkey.def`：`Esc`（设置/退出）与 `Backspace`（取消）独立键码、回车/`Z` 确认、`Space` 隐藏文本框、`A` 自动、`S` 快进、`R`/`PageUp` 履历、`V` 语音重放、`W` 菜单、`Ctrl` 强制快进、`F1`/`F2` 快存快读及 `F3`–`F12`。

## 与上游的差异

本仓库基于 [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat)（`f5b0c73` 起点）持续扩展：

- 新增 `host/`：《Hentai Prison》配置头 `port_config.h` 与离屏 ANGLE Metal 实包审计器 `audit_henpri_assets.cpp`
- 新增 `scripts/`：ANGLE 提取、FFmpeg 7.1.1 静态构建、源码树 SHA 新鲜度校验、断点续跑流水线与原子打包验签脚本
- 扩展 `engine/`：
  - 新增统一配置驱动 macOS AppKit + ANGLE Metal 宿主 `src/host/port_app.mm`（含 Retina 自动分档 2× FBO 与 200% HiDPI 字体超采样、`kqueue` 帧节拍、休眠/弹窗挂起、WindowBridge 全屏与 `iarsys64` 分辨率桥接、首启同会话全 CG 解锁前自动刷盘备份与 `full_cg_unlock.zip` 白名单打包校验，以及 `--headless-qa` / `--render-scale` 离屏闭环验证模式）
  - 新增 RFT3 外字点阵字体渲染与 TTF 混排、Theora 0 字节重复帧容错与同步 `_m.ogv` 灰度遮罩合成、`GlyphAtlas` 阴影与东亚负字距（20 页图集防 2× 驱逐抖动）、非全屏透明像素 8×8 Alpha 采样与 `clickablethreshold` 命中及全屏不透明背景层拦截（修复 Extra CG 鉴赏点击穿透）
  - 修复编译态 `[jump]/[call]` 前置 `FilterTag` 条件判断、`[wait time=0]` / `[wait video=...]` / `[video loop=...]` 解析、`[tweenset]` 无限段检查点与缩略图路径归一化、孤立原生 `autosave.dat` 自动建索引，以及 `ARCV v2` BGM/SE 连续性恢复

## 给 AI agent 的说明

如果您是替玩家构建本项目的 agent：

1. 先向玩家询问正版游戏目录路径。严禁把任何游戏文件、存档或提取出的游戏图标提交进仓库。
2. 用上面的 SHA-256 核对版本；不一致时先告知玩家该版本未经实测，再继续。
3. 运行 `GAME_DIR=… ./scripts/pipeline.sh`（若 `APP_OUT_DIR` 下已有 `Hentai Prison.app`，脚本会把旧包移入 `~/.Trash`）。
4. 出错时先看终端输出与 `state/pipeline.log`，运行时问题查看 `~/Library/Application Support/Hentai Prison/Logs/engine.log`。

## 致谢

- [SIRENA-Core/artemis-compat](https://github.com/SIRENA-Core/artemis-compat)：本移植所基于的开源 Artemis 引擎运行时实现
- ANGLE（Google）、FFmpeg、Lua 5.1（PUC-Rio）、stb（Sean Barrett）、bc7enc/bc7decomp（Richard Geldreich, Jr.）

## 许可证

[GPL-3.0-or-later](LICENSE)，与上游一致。第三方组件见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。许可证不涵盖游戏本身。
