# 四小只 · 构建和调试

[返回首页](README.md) · [素材署名](CREDITS.md)

## 下载源码后如何构建

源码目录可以独立构建。准备 Node.js 22.12+ 或 24、支持中文的系统字体与 npm。安装构建依赖需要联网。项目使用 Noto Sans CJK SC 或微软雅黑绘制中文气泡。

```sh
npm install
npm run assets
npm run web
```

打开生成的 `output/四小只-2.4.1试玩.html` 即可离线试玩。点击「四支舞」「趣味节目」或「经典互动」。数字键按当前页顺序选节目，空格暂停，暂停时右方向键前进一帧。浏览器版跟随浏览器刷新调度。

### 可选的本地原声

源码包保留四张角色参考图和补绘素材，未包含录屏及音乐。缺少音轨时可直接构建完整的静音版。若你有可用的四条音轨，可把它们放入 local 目录，文件名为 music1.wav、music2.wav、music3.wav、music4.wav，使用 48 kHz、双声道、小端 16 位 PCM WAV。也可在本地安装 FFmpeg 后，依次提供翻滚麦克风、交叉步、探头摇摆舞、我真的特别爱你的本地配乐。脚本会截取 7.825、14.550、12.500、11.720 秒并调节音量。

```sh
bash build/music.sh one.wav two.wav three.wav four.wav
npm run assets
npm run web
```

原声会编入本地成品。发布静音版前，请用不含 local 目录的干净检出重新生成资源，检查 build/music.h 里的 HAVE_TRACKS 为 0。

### Windows x64 本机编译与验收

本次使用 Node 24、Python 3.12 和 Zig 0.13.0。先按上文安装 npm 依赖并生成 assets 和 web。如果是路径内带空格的 Windows 环境，请在源码根目录打开 PowerShell。可用环境变量 ZIG_EXE 指定 zig.exe 的完整路径，已安装 Zig 时省略 pip 步骤。

```powershell
python -m pip install ziglang==0.13.0
python build/compile-win.py . desktop
Copy-Item -LiteralPath output/win64/FourFriends.exe -Destination output/四小只.exe
python build/compile-inspect.py output/四小只.exe
python build/compile-smoke.py output/四小只.exe 51
```

以下命令用同一编译器运行检查。每次更新资源后重新编译需要使用的各个目标。构建脚本按嵌入内容区分汇编缓存，并逐字节校验图集和 WAV。meter 仅在单独编译的测量版里记录成功提交数。

```powershell
python build/compile-win.py . check testWin motiontest dancecheck fancheck proof sample video meter
& output/win64/check.exe
& output/win64/testWin.exe
foreach ($hz in 120,144,165,240) { & output/win64/testWin.exe fast $hz }
& output/win64/motiontest.exe
& output/win64/dancecheck.exe output/contacts.csv
& output/win64/fancheck.exe
node build/roll-contact.cjs
node build/testJS.cjs
$env:FLF_PROOF = (Resolve-Path output/win64/proof.exe).Path
node build/boards.cjs
python build/compile-smoke.py output/win64/meter.exe 51
```

可选浏览器检查用已安装在默认路径的 Chrome、Edge 和 Playwright，运行 `npm install --no-save playwright`、`node build/browser-test.cjs`。浏览器以离线、静音方式运行，包含原声时才检查播放时钟。离屏导出工具 `video.exe` 以二进制 BGRA 写到标准输出，可用 Python subprocess 管道连接 FFmpeg，参数见 `build/compile-video.c`。实机启动验证会显示本次编译的桌宠并在结束时关闭该实例。运行前请退出相同版本的桌宠。

### 可选的 GCC 编译

保留 MinGW-w64 的备用命令，2.4.1 在本机使用上面的 Zig 流程。

```sh
gcc -O2 -mwindows -ffreestanding -fno-strict-aliasing -fno-stack-protector -fno-builtin -nostdlib -Wl,--entry,start -Wl,--stack,2097152 -o output/四小只.exe project/desktop.c project/resources.S -luser32 -lgdi32 -lshell32 -lwinmm -lkernel32 -lgcc
```

### 原有 Linux x86-64 交叉构建路径（本次未复测）

使用 GCC 14、Python 3（命令为 python）、LLVM 19.1 共享库及带 i386pep 的 GNU binutils 2.44。先按上面步骤完成 npm 资源和网页构建。

```sh
node build/imports.cjs
sh build/imp.sh build/*.def
sh build/windows.sh
cp build/FourFriends.exe output/四小只.exe
gcc -c build/elf.S -o build/elf.o
bash build/tests.sh
bash build/run-inspection.sh
```

检查脚本会在 output/QA 生成原图对照、深浅背景动作图和抬脚短样。motiontest 会核验四舞 5,592 帧的角色图层和部分支撑脚坐标，并报告当前系统的离屏绘制用时。使用 FFmpeg、ffprobe 和 libx264。

构建后自动检查未初始化变量和向量指令的地址对齐。测试覆盖窗口和菜单模拟、定时器、拖拽与击掌、四种尺寸下的动作状态和网页脚本。模拟结果无法保证实际 Windows 设备的刷新速度。装有 libwebp_anim 的 FFmpeg 可通过 `bash build/feature.sh` 重新生成 README 的无声互动动图。另有可选命令 `bash build/video.sh`，使用带 libx264 的 FFmpeg 和 ffprobe 导出 120 fps 演示。

## 修改动作与对白

- `project/cues.cjs` 中的时间表是四段舞蹈的动作依据。修改后执行 `npm run assets`，会生成 C 和网页共用的关键姿势数据。行内的左右以观众视角为准。
- `project/choreo.h` 处理插值、脚底位置、分层绘制、翻滚和队形。
- `project/models.cjs` 定义每只角色的锚点和轮廓，`project/atelier.cjs` 构建分层素材。桌面与网页使用相同的坐标和姿势。调整图层后应重新执行资源构建。
- `project/rig.cjs` 绘制麦克风与点缀。shoeArt、armArt、turnArt、rollArt 和 landingArt 以角色为行。trimArt 单独收纳方向修正画稿，其槽位对应表在 pack.cjs 中。
- `project/engine.h` 负责角色移动、抛掷、节目切换与经典动作，`project/shows.h` 编排新增八组节目。坐标以脚底为锚点，时间单位为秒。
- `project/assets` 里的 10 组旧版姿势图集各有四行四列。行顺序是大肥鱼、GPT、Gemini、Claude。每个角色的姿势编号从 0 到 39，图集顺序见 `project/pack.cjs`。保留透明间距。
- `project/pack.cjs` 中的 words 保存对白，`project/props.cjs` 绘制小道具。修改后重新生成资源。触摸台词按角色连续排列，请保留顺序。
- `project/render.h` 负责亚像素绘制与透明像素点击判定。`project/desktop.c` 管理透明窗口、托盘、计时和右键菜单。
- `project/web.cjs` 将动作头文件中的有限 C 语法转换给试玩页使用。如引入新的 C 语法，需同步维护转换和测试。

## 2.4.1 造型和动作

`project/cues.cjs` 保存 534 个带时间戳的动作点。程序按经过时间插值，转身、团身、鞠躬等动作切换到独立姿势。请在「站姿对照」中检查自然站姿，点播后用「暂停舞蹈」和「下一帧」检查遮挡。舞蹈特效和名字可以分别关闭。快速转身的过渡仍受画稿数量限制。

下表是三视图的纵坐标。单位为像素，以每张原图左上为原点。最高点包含发梢或角，最低点取鞋底。裙下占比按正中裙摆下缘到鞋底的距离除以总高估算，只用于自然站姿。

| 角色 | 最高点 | 下巴 | 肩 | 腰 | 正中裙摆 | 鞋底 | 裙下占比 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 大肥鱼 | 185 | 581 | 593 | 650 | 785 | 825 | 6.3% |
| 白龙 | 184 | 505 | 528 | 610 | 806 | 850 | 6.6% |
| 星猫 | 204 | 536 | 554 | 636 | 724 | 841 | 18.4% |
| 大小姐 | 194 | 517 | 539 | 603 | 792 | 829 | 5.8% |

![原图正面与分层站姿](preview/standing.png)

## 2.4.1 动画代码

- `steps.h` 用屏幕方向的分段步幅和支撑区间描述移动，落脚与衣摆分开。每轮在双脚着地时衔接。
- `entrance.h` 控制队列、探头和遮挡，未轮到的人不提交任何绘制项。显露边界同时影响 C 和网页命中测试。
- `hands.cjs`、`sleeves.h` 拆开肘、前臂、手掌。 `atelier.cjs` 从三视图派生表情、呆毛和猫耳。动作均由时间决定，暂停、跳转和重播不保留上一帧的积分状态。
- `tumble.cjs` 生成 40 张补间画稿和按角度采样的支撑轮廓，写出 `build/roll.h`，由 `tumble.h` 与网页共用。
- 20 项节目测试覆盖 4 种布局，动作测试按每秒 120 步验证 939、1,746、1,740、1,407 帧。支撑脚统计是模型坐标，翻滚统计使用图集轮廓。窗口提交、显示器刷新和视频编码帧率分别计算。

## 私有文件

请勿将 local、output、原始参考、提取帧、原声、带原片对照、打包资源或带原声的测试文件放入源码归档。无音乐时 `build/music.h` 的 HAVE_TRACKS 值应当为 0。

第四支舞的手势和时间轴见 project/fan-art.cjs、fan-score.cjs 和 fan.h。探头舞归位见 project/engine.h。四舞连播共 46.595 秒。
