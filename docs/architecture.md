# Architecture - RK3588 V4L2 Edge AI Pipeline

## 1. 数据链路

```text
Camera Sensor
  ↓
V4L2 Driver
  ↓ mmap / DMA-BUF
Capture Thread
  ↓ queue / buffer pool
Preprocess Thread
  ↓ resize / convert / normalize / NEON
Inference Thread
  ↓ MNN / INT8 / YOLOv5n
Postprocess Thread
  ↓ NMS / result formatting
Output Thread
```

## 2. 模块划分

| 模块 | 作用 | 关键指标 |
|---|---|---|
| Capture | 从 `/dev/videoX` 获取视频帧 | capture latency、drop rate |
| Preprocess | resize、format convert、normalize | preprocess time、CPU usage |
| Inference | MNN / INT8 模型推理 | inference time、model size |
| Postprocess | NMS、坐标映射 | postprocess time |
| Output | 输出检测结果或可视化 | end-to-end latency |

## 3. mmap / DMA-BUF / zero-copy

- `mmap`：用户态映射驱动分配的 buffer，减少 `read()` 产生的数据拷贝。
- `DMA-BUF`：跨设备共享 buffer，使 Camera、RGA、NPU、Display 等模块可以复用同一块物理内存。
- zero-copy：工程目标是减少 CPU memcpy，不代表系统内绝对没有任何拷贝。

## 4. Pipeline 并行

串行：

```text
Capture → Preprocess → Inference → Postprocess → Output
```

并行：

```text
Capture    frame0 frame1 frame2
Preprocess        frame0 frame1 frame2
Inference                frame0 frame1
Output                          frame0
```

多线程 pipeline 能提升吞吐率，但需要控制队列长度、buffer 生命周期和丢帧策略。
