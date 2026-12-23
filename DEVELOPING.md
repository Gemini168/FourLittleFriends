# 四小只 · 构建和调试

[返回首页](README.md) · [素材署名](CREDITS.md)

## 下载源码后如何构建

源码目录可以独立构建。准备 Node.js 22.12+ 或 24、支持中文的系统字体与 npm。安装构建依赖需要联网。项目使用 Noto Sans CJK SC 或微软雅黑绘制中文气泡。

```sh
npm install
npm run assets
npm run web
```

打开生成的 `output/四小只-2.2试玩.html` 即可离线试玩。点击「三支舞」「趣味节目」或「经典互动」。数字键按当前页顺序选节目，空格暂停，暂停时右方向键前进一帧。浏览器版跟随浏览器刷新调度。

### 可选的本地原声

源码包保留四张角色参考图和补绘素材，未包含录屏及音乐。缺少音轨时可直接构建完整的静音版。若你有可用的三条音轨，可把它们放入 local 目录，文件名为 music1.wav、music2.wav、music3.wav，使用 48 kHz、双声道、小端 16 位 PCM WAV。也可在本地安装 FFmpeg 后，依次提供翻滚麦克风、交叉步、探头摇摆舞的本地配乐。脚本会截取 7.825、14.600、12.500 秒并调节音量。

```sh
bash build/music.sh /path/to/one.wav /path/to/two.wav /path/to/three.wav
npm run assets
npm run web
```

原声会编入本地成品。发布静音版前，请用不含 local 目录的干净检出重新生成资源，检查 build/music.h 里的 HAVE_TRACKS 为 0。

### Windows x64 本机构建（备选，未实机验证）

需要 64 位 MinGW-w64 GCC 和 UTF-8 环境。先完成上面的资源构建，再运行以下命令。下列为 Windows 开发者提供的替代编译方式，本次发行包采用下一节的 Linux 交叉构建方式。

```sh
gcc -O2 -mwindows -ffreestanding -fno-strict-aliasing -fno-stack-protector -fno-builtin -nostdlib -Wl,--entry,start -Wl,--stack,2097152 -o output/四小只.exe project/desktop.c project/resources.S -luser32 -lgdi32 -lshell32 -lwinmm -lkernel32 -lgcc
```

### 复现 Linux x86-64 交叉构建和测试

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

检查脚本会在 output/QA 生成原图对照、深浅背景动作图和抬脚短样。motiontest 会核验三舞 4,191 帧的角色图层和部分支撑脚坐标，并报告当前系统的离屏绘制用时。使用 FFmpeg、ffprobe 和 libx264。

构建后自动检查未初始化变量和向量指令的地址对齐。测试覆盖窗口和菜单模拟、定时器、拖拽与击掌、四种尺寸下的动作状态和网页脚本。模拟结果无法保证实际 Windows 设备的刷新速度。装有 libwebp_anim 的 FFmpeg 可通过 `bash build/feature.sh` 重新生成 README 的无声互动动图。另有可选命令 `bash build/video.sh`，使用带 libx264 的 FFmpeg 和 ffprobe 导出 120 fps 演示。

## 修改动作与对白

- `project/cues.cjs` 中的时间表是三段舞蹈的动作依据。修改后执行 `npm run assets`，会生成 C 和网页共用的关键姿势数据。行内的左右以观众视角为准。
- `project/choreo.h` 处理插值、脚底位置、分层绘制、翻滚和队形。
- `project/models.cjs` 定义每只角色的锚点和轮廓，`project/atelier.cjs` 构建分层素材。桌面与网页使用相同的坐标和姿势。调整图层后应重新执行资源构建。
- `project/rig.cjs` 绘制麦克风与点缀。shoeArt、armArt、turnArt、rollArt 和 landingArt 以角色为行。trimArt 单独收纳方向修正画稿，其槽位对应表在 pack.cjs 中。
- `project/engine.h` 负责角色移动、抛掷、节目切换与经典动作，`project/shows.h` 编排新增八组节目。坐标以脚底为锚点，时间单位为秒。
- `project/assets` 里的 10 组旧版姿势图集各有四行四列。行顺序是大肥鱼、GPT、Gemini、Claude。每个角色的姿势编号从 0 到 39，图集顺序见 `project/pack.cjs`。保留透明间距。
- `project/pack.cjs` 中的 words 保存对白，`project/props.cjs` 绘制小道具。修改后重新生成资源。触摸台词按角色连续排列，请保留顺序。
- `project/render.h` 负责亚像素绘制与透明像素点击判定。`project/desktop.c` 管理透明窗口、托盘、计时和右键菜单。
- `project/web.cjs` 将动作头文件中的有限 C 语法转换给试玩页使用。如引入新的 C 语法，需同步维护转换和测试。

## 2.2 造型和动作

`project/cues.cjs` 保存 253 个带时间戳的动作点。程序按经过时间插值，转身、团身、鞠躬等动作切换到独立姿势。请在「站姿对照」中检查自然站姿，点播后用「暂停舞蹈」和「下一帧」检查遮挡。舞蹈特效和名字可以分别关闭。快速转身的过渡仍受画稿数量限制。

下表是三视图的纵坐标。单位为像素，以每张原图左上为原点。最高点包含发梢或角，最低点取鞋底。裙下占比按正中裙摆下缘到鞋底的距离除以总高估算，只用于自然站姿。

| 角色 | 最高点 | 下巴 | 肩 | 腰 | 正中裙摆 | 鞋底 | 裙下占比 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 大肥鱼 | 185 | 581 | 593 | 650 | 785 | 825 | 6.3% |
| 白龙 | 184 | 505 | 528 | 610 | 806 | 850 | 6.6% |
| 星猫 | 204 | 536 | 554 | 636 | 724 | 841 | 18.4% |
| 大小姐 | 194 | 517 | 539 | 603 | 792 | 829 | 5.8% |

![原图正面与分层站姿](preview/standing.png)

## 公开静音构建的测试范围

- Linux x86-64 离屏测试检查了 19 组节目、4 种布局，共 87,400 帧。模拟窗口测试覆盖菜单、定时、拖拽、击掌和 120、144、240 Hz 目标时钟。
- 三舞在 118 和 196 像素两档下分别按 1/120 秒步进，单轮 4,191 帧。测试断言所选支撑阶段连续帧之间的落点不动，不能代替逐帧视觉检查。
- 试玩页通过 Node Canvas 和模拟 DOM 的节目切换、拖拽击掌及窄屏测试。未完成真实 Windows 桌面及各浏览器的兼容性和实际帧率测量。
