# RK3588 V4L2 Edge AI Low-Latency Video Pipeline

> 面向 **RK3588 / 边缘 AI 视频链路优化 / 智能座舱摄像头应用** 的嵌入式 Linux 项目。  
> 项目重点展示：V4L2、mmap、DMA-BUF、zero-copy、NEON 图像预处理、ONNX / MNN / INT8、多线程 pipeline 与端侧性能统计。

## 1. 项目定位

本仓库用于展示 RK3588 平台上的端侧视觉 AI 工程链路。项目不强调模型训练创新，而是强调嵌入式部署、视频链路优化和系统性能可观测性。

```text
Camera Capture → Preprocess → Inference → Postprocess → Output
```

适配场景：

- 智能座舱摄像头 / DMS / OMS 端侧部署
- 边缘视觉检测终端
- RK3588 / ARM SoC 多媒体链路优化
- V4L2 + AI inference pipeline 工程实践

## 2. 技术栈

| 模块 | 内容 |
|---|---|
| Platform | RK3588 / ARM Linux |
| Video | V4L2、mmap、DMA-BUF、zero-copy |
| Preprocess | resize、format convert、normalize、NEON |
| Inference | ONNX、MNN、INT8、YOLOv5n |
| Pipeline | multi-thread、queue、buffer pool |
| Benchmark | FPS、latency、CPU usage、drop rate |
| Tools | v4l2-ctl、perf、top、MNN benchmark |

## 3. 仓库结构

```text
.
├── README.md
├── apps
│   ├── v4l2_capture            # V4L2 mmap 采集 demo
│   ├── neon_preprocess         # NEON 预处理 benchmark 骨架
│   ├── mnn_infer               # MNN / ONNX / INT8 部署说明
│   └── pipeline_demo           # 多线程 pipeline demo
├── configs
│   └── build_notes.md          # RK3588 构建说明
├── models
│   └── README.md               # 模型文件与转换说明；大文件不入库
├── scripts
│   ├── v4l2_probe.sh           # 摄像头设备能力探测
│   └── benchmark_pipeline.sh   # pipeline benchmark 脚本
├── docs
│   ├── architecture.md
│   ├── test-report.md
│   ├── performance-report.md
│   └── interview-guide.md
├── logs
└── tools
```

## 4. 快速开始

### 4.1 编译 V4L2 capture demo

```bash
cd apps/v4l2_capture
make
./v4l2_capture /dev/video0 640 480
```

### 4.2 查看摄像头能力

```bash
./scripts/v4l2_probe.sh /dev/video0
```

### 4.3 编译 NEON preprocess benchmark

```bash
cd apps/neon_preprocess
make
./neon_preprocess_bench
```

### 4.4 编译 pipeline demo

```bash
cd apps/pipeline_demo
make
./pipeline_demo
```

## 5. 简历对应关系

| 简历描述 | 仓库位置 |
|---|---|
| V4L2 摄像头采集 | `apps/v4l2_capture/` |
| mmap / DMA-BUF / zero-copy | `apps/v4l2_capture/`、`docs/architecture.md` |
| NEON 预处理优化 | `apps/neon_preprocess/` |
| ONNX / INT8 / MNN | `apps/mnn_infer/`、`models/README.md` |
| 多线程 pipeline | `apps/pipeline_demo/` |
| FPS / latency / CPU / drop rate | `docs/performance-report.md` |
| 端侧部署讲解 | `docs/interview-guide.md` |

## 6. 当前性能目标

| 模块 | 指标 | 目标 / 简历口径 |
|---|---:|---:|
| Capture | 单帧采集延迟 | 80ms → 15ms |
| Preprocess | resize / convert / normalize | 约 2.5x |
| Model | INT8 量化 | 体积约 -75% |
| Inference | YOLOv5n | 约 3x |
| End-to-end | latency | < 50ms |
| Throughput | FPS | > 20 FPS |

> 正式投递前，请用真实板端测试结果替换 `docs/performance-report.md` 中的 TODO 数据。

## 7. 待补充真实材料

- `logs/v4l2_probe.log`
- `logs/v4l2_capture.log`
- `logs/neon_benchmark.log`
- `logs/mnn_benchmark.log`
- `logs/pipeline_latency.log`
- 输入分辨率、模型输入尺寸、batch size、量化方式
- CPU / NPU / GPU 执行位置说明

## 8. 面试讲解主线

```text
V4L2 采集 → mmap / DMA-BUF 降低拷贝 → NEON 预处理 → MNN INT8 推理 → 多线程 pipeline → latency / FPS 统计
```

重点强调：本项目不是算法训练项目，而是嵌入式 Linux 视频链路和端侧 AI 部署项目。
