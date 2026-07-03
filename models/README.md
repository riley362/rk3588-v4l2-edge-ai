# Models

Place model files here manually.

Suggested pipeline:

```text
PyTorch .pt → ONNX → MNN FP32 → MNN INT8
```

Do not commit large model files to GitHub unless necessary. Use release assets or provide download instructions.

Recommended ignored file types:

- `*.onnx`
- `*.mnn`
- `*.rknn`
