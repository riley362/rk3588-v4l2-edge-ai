# Interview Guide - RK3588 V4L2 Edge AI Pipeline

## 1. 30 秒项目介绍

本项目基于 RK3588 平台构建端侧视觉 AI 推理链路，主要工作包括 V4L2 摄像头采集、mmap / DMA-BUF 减少拷贝、NEON 图像预处理优化、ONNX 到 MNN 的 INT8 部署，以及 Capture、Preprocess、Inference、Postprocess、Output 五级多线程 pipeline 的性能统计与优化。

## 2. 面试官可能追问

- V4L2 采集流程是什么？
- `VIDIOC_REQBUFS`、`VIDIOC_QBUF`、`VIDIOC_DQBUF` 分别做什么？
- mmap 和 DMA-BUF 有什么区别？
- zero-copy 是绝对零拷贝吗？
- NEON 优化了哪些预处理操作？
- INT8 量化为什么能加速和缩小模型？
- 为什么使用 MNN 而不是 RKNN？
- pipeline 为什么能提高吞吐？
- 20 FPS 和 <50ms 延迟如何解释？

## 3. 回答主线

```text
采集链路 → 内存拷贝优化 → 预处理优化 → 推理部署 → pipeline 并行 → 性能统计
```

## 4. 风险提示

如果当前只完成 MNN 链路，不要在面试中说已经完成 RKNN / RKNPU 部署。可以说：MNN 用于先打通端侧部署闭环，RKNN / RGA 是后续迁移方向。
