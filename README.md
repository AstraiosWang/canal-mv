# CANAL / Counterflow

Anomalie《Canal》的几何动画 MV 渲染工程，基于第二十版。C++17 和 Direct3D 11 生成画面，HLSL 负责材质、灯光和画面合成，Python 将帧流送入 FFmpeg。时长约 3 分 59 秒，60 fps，共 14,345 帧。

## 运行环境

- Windows x64，支持 AVX2 的处理器和支持 Direct3D 11 的显卡
- Visual Studio 2022 或 Build Tools，安装「使用 C++ 的桌面开发」、MSVC x64 和 Windows SDK
- Python 3.10 或更高版本，使用 `imageio-ffmpeg` 提供的 FFmpeg

在仓库根目录打开 PowerShell。构建脚本通过 vswhere 查找编译工具，也可从 x64 Native Tools 命令提示符运行。

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\build.bat
.\.venv\Scripts\python.exe smoke.py
```

测试会渲染 119 个剪辑节点各自的中间帧，以及片头过渡和片尾的 5 个额外时刻。

## 导出

先用较低分辨率检查开场，默认只输出画面。

```powershell
.\.venv\Scripts\python.exe render.py --duration 10 --width 960 --scale 1 --out output/intro.mp4
```

完整导出时，将下面的路径改为本机从第 0 秒开始、与原剪辑时间一致的音频文件。省略 `--audio` 可生成无声视频。仓库不含原曲录音和成片。

```powershell
.\.venv\Scripts\python.exe render.py --audio "D:\Music\Anomalie - Canal.mp3"
```

默认输出为 `output/Canal_XX.mp4`，1920 × 1080，H.264，提供音频时编码为 AAC。程序会拒绝覆盖已存在的文件。显存不足时先尝试 `--scale 1`。只渲染局部可使用 `--start 98.2 --duration 4`，时间以秒计，起止按帧取整。

## 工程结构

| 文件 | 用途 |
| --- | --- |
| `film.cpp`、`optic.hlsl` | Direct3D 管线、着色器、帧采样和读回 |
| `space.h`、`scenes.h`、`splice.h` | 场景调度、相机和转场 |
| `current.h`、`scoreV.h` | 银蓝波浪、字形和键盘 |
| `music.h`、`data/score.txt` | 声部事件、时间、强度、时值、音高和分组 |
| `data/cuts.dat` | 镜头起点、场景代号及变体编号 |
| `data/amps.bin` | 每秒 200 组的六通道强度包络，每组为六个小端 float32 |
| `data/notes.dat`、`data/strings.dat` | 键盘和弦乐等镜头使用的演奏事件 |
| `render.py` | 全片或区间渲染、可选配乐和编码 |

这些时序数据针对《Canal》编排。替换音频不会重新分析节拍。工程从场景代码重新渲染全部镜头，无需旧版本目录或成片。重新编码的结果可能与剪辑母版存在细微差异。
