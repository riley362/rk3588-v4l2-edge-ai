# Build Notes

## Cross Compile

```bash
export CROSS_COMPILE=aarch64-linux-gnu-
export CC=${CROSS_COMPILE}gcc
```

## Dependencies

- Linux headers
- V4L2 API
- pthread
- MNN library, if running inference demo

## RK3588 Native Optimization TODO

- Replace CPU resize with RGA
- Replace MNN inference with RKNN Runtime
- Use DMA-BUF to share camera / RGA / NPU buffer
