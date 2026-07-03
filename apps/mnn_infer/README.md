# MNN Inference Demo Placeholder

本目录用于放置 MNN 推理 demo。由于不同平台的 MNN 安装路径不同，本模板先提供构建思路。

## Suggested flow

```text
PyTorch YOLOv5n.pt
    ↓ export.py
ONNX model
    ↓ MNNConvert
MNN FP32 model
    ↓ calibration / quantization
MNN INT8 model
    ↓ benchmark / custom inference
Runtime profiling
```

## Example commands

```bash
# Convert ONNX to MNN
MNNConvert -f ONNX --modelFile yolov5n.onnx --MNNModel yolov5n_fp32.mnn --bizCode MNN

# Benchmark
benchmark.out yolov5n_fp32.mnn 10 0 0 4
```

## TODO

- Add `mnn_infer.cpp`
- Add preprocessing / postprocessing adapter
- Add timing logs: preprocess / inference / NMS / total latency
