# 四小只的创作来源

## 角色

- 大肥鱼的原型「溟月」出自上善无形。DeepSeek 女仆鲸鱼娘的二次设计，以及 GPT、Gemini 和 Claude 的社区拟人形象来自 ZipZipPipe。可参考 [大 AI 和小 AI 们](https://www.bilibili.com/video/BV1tE9XBbErS/)。
- 角色比例和造型依据 SelinLee 整理的 [AI 萌化百科 Q 版三视图](https://selinlee.github.io/ai-moe-atlas/zh/chibi/)，该页列有各角色的原型与参考记录。
- 四小只的 160 个姿势以这些参考图为基础，经 AI 辅助重新绘制，增加了乐器、道具、表情和新动作。角色的部分服装、配饰和细节会发生变化。雪景与夜景均为本项目生成的演示背景。
- 大肥鱼相关改编形象沿用 [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans) 的署名、非商业和相同方式共享要求。其他角色保留各自的作者署名和原作使用条件。请勿将全部图像统一标注为可自由商用。
- 本项目供个人非商业使用。代码和素材分开管理，未给整个仓库指定统一的开源许可证。再次分发前，请分别核对角色设计、图像及代码的使用条件。

## 交互参考

感谢 [PC2005-cloud/dsh-pet](https://github.com/PC2005-cloud/dsh-pet) 和 [ShiZhenan98/dsh-blue-fat-fish-pet](https://github.com/ShiZhenan98/dsh-blue-fat-fish-pet) 公开介绍的桌宠待机、悬停回应与抛掷交互。四小只独立实现动作编排、物理效果与绘制，未打包以上插件的程序或动画媒体。

## 构建工具

构建使用 GCC、GNU binutils、LLVM、Node.js、sharp、pngjs 和 @napi-rs/canvas。字体来自构建机器，运行包仅包含预绘的文字图像。导出演示可使用 FFmpeg。这些工具及其完整依赖未随桌宠程序发行。

## 动作改编

- 三支舞通过时间点、动作方向与队形重新编排。第一支的动作参考可见「小诚xcheng」署名。其他动作参考的作者尚未确认，欢迎通过项目 Issues 补充公开出处。
- 2.2 按四张 Q 版三视图分层处理造型和衣服，使用 AI 辅助补绘袖口、手、鞋、转身、翻滚、落地和鞠躬。动作由程序根据时间和关键姿势绘制。
- 仓库及公开下载包不包含舞蹈录屏、视频片段或原声音轨。舞蹈和音乐的权利归相应权利人。首页动图由本项目的堆雪人、打雪仗、泡泡和纸飞机互动直接渲染。
