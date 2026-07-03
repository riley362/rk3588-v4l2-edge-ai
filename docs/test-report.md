# Test Report - RK3588 V4L2 Edge AI Pipeline

## 1. 测试环境

| 项目 | 内容 |
|---|---|
| Board | RK3588 development board |
| Kernel | Linux 5.10 / TODO |
| Camera | TODO |
| Resolution | TODO |
| Pixel format | TODO |
| Model | YOLOv5n / TODO |
| Runtime | MNN / TODO |
| Test date | TODO |

## 2. V4L2 设备能力

```bash
./scripts/v4l2_probe.sh /dev/video0 | tee logs/v4l2_probe.log
```

| 项目 | 结果 |
|---|---|
| device | TODO |
| supported format | TODO |
| resolution | TODO |
| fps | TODO |

## 3. Capture 测试

| 指标 | 结果 |
|---|---:|
| frame count | TODO |
| avg capture latency | TODO |
| max latency | TODO |
| drop rate | TODO |

## 4. Preprocess 测试

| 项目 | 普通 C | NEON | 加速比 |
|---|---:|---:|---:|
| resize | TODO | TODO | TODO |
| format convert | TODO | TODO | TODO |
| normalize | TODO | TODO | TODO |

## 5. Inference 测试

| 模型 | 精度 | 模型大小 | 推理耗时 |
|---|---|---:|---:|
| FP32 | TODO | TODO | TODO |
| INT8 | TODO | TODO | TODO |

## 6. Pipeline 测试

| 指标 | 结果 |
|---|---:|
| FPS | TODO |
| end-to-end latency | TODO |
| CPU usage | TODO |
| memory usage | TODO |
| drop rate | TODO |
