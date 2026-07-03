# Performance Report - RK3588 V4L2 Edge AI Pipeline

## 1. 性能汇总

| 模块 | 优化前 | 优化后 | 优化方式 |
|---|---:|---:|---|
| Capture | 80ms / TODO | 15ms / TODO | mmap / DMA-BUF |
| Preprocess | TODO | TODO | NEON |
| Model size | TODO | -75% / TODO | INT8 quantization |
| Inference | TODO | 3x / TODO | MNN INT8 |
| End-to-end | TODO | <50ms / TODO | multi-thread pipeline |
| Throughput | TODO | >20 FPS / TODO | pipeline + buffer pool |

## 2. 测量方法

建议使用：

- `clock_gettime(CLOCK_MONOTONIC, ...)` 统计模块耗时
- `perf stat / perf top` 分析 CPU 热点
- `top / htop` 观察 CPU 和内存
- `v4l2-ctl --stream-mmap` 验证摄像头链路
- `MNN benchmark` 记录推理耗时

## 3. 关键解释

### 20 FPS 与 50ms 是否矛盾？

不一定矛盾。20 FPS 表示吞吐率，50ms 表示单帧端到端延迟。在 pipeline 并行场景下，吞吐率和单帧延迟不是完全等价指标。

### 为什么 INT8 模型体积约减少 75%？

FP32 参数通常占 4 bytes，INT8 参数占 1 byte，因此权重存储理论上可减少约 75%。实际模型大小还受算子、元信息和 runtime 格式影响。

### 为什么 mmap / DMA-BUF 能降低延迟？

它们减少 CPU 参与的整帧数据拷贝，使视频帧可以通过映射或共享 buffer 在模块间流转。
