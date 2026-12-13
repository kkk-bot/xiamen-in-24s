# 厦门 · 一弧山海

这是我的家乡，厦门。24 秒里，从鼓浪屿的琴键走进中山路骑楼，沿沙坡尾去吃一碗沙茶面。到了中秋，听六颗骰子落进瓷碗。

[下载博饼精修原片 · 约 163 MiB](https://github.com/kkk-bot/xiamen-in-24s/releases/download/v1.0.0/xiamen-2160x2880.mp4) · [手机预览 · 约 11 MiB](preview/xiamen.mp4) · [逐镜剪辑表](shots.csv) · [18 幕行楷标注](labels.csv)

[![鼓浪屿、沙坡尾、沙茶面、中秋博饼、送王船和白鹭](preview/stills.jpg)](preview/xiamen.mp4)

## 影片

全片 36 个镜头，24 fps，共 576 帧。高清版为 2160 × 2880 竖屏，H.264 视频和 AAC 立体声。场景以 AI 生成的 30 张 1086 × 1448 独立画面为基础，建筑与民俗细节经过艺术化处理。渲染程序将这些画面放大后与动画和文字合成。

从第 11.625 秒开始，六颗骰子在青花瓷碗中翻滚。碰撞、旋转、点数凹槽、阴影和运动模糊由 [运动模拟](src/motion.h) 与 [渲染代码](src/render.h) 计算。片头和片尾只保留主标题。

## 在 macOS 上重新渲染

需要 Python 3.10 或更新版本、Apple Clang、FFmpeg（含 libx264）与 ffprobe，以及系统字体行楷、宋体和 Times New Roman。字体路径见 [titles.py](src/titles.py)。项目使用 Apple 的 Grand Central Dispatch，在其他平台运行需要调整并行渲染和字体路径。

在仓库根目录运行以下命令。

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements.txt
bash render.sh
```

输出为 `build/rebuilt.mp4`。素材已在 [assets](assets) 中，渲染阶段无需模型或 API 密钥。重新渲染会从头合成配乐和全部画面。编码器、字体和随机数实现可能影响输出。发行原片的校验值见 [SHA256SUMS](SHA256SUMS)。

## 创作参考

剪辑节拍、弧线构图和英文字幕的出现时机参考 [zahT3 的《China》](https://github.com/zahT3/china)，尤其是 [V9.15 剪辑表](https://github.com/zahT3/china/blob/main/china-v5-claude/cut_v915.py) 与 [配乐编排](https://github.com/zahT3/china/blob/main/china-v5-claude/audio/score_v11.py)。厦门画面和配乐在本项目中另行制作。仓库未收录参考片及其音视频素材。
