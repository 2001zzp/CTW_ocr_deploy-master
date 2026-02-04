# 依赖库说明 (Library Dependencies)

## ⚠️ 重要提示

由于 GitHub 文件大小限制，`lib/` 目录中的依赖库文件未包含在此仓库中。

## 📦 需要的依赖文件

您需要在 `lib/` 目录下放置以下 DLL 文件：

- `libcrypto-3-x64.dll` (约 6.1 MB)
- `libiomp5md.dll` (约 1.7 MB)
- `libssl-3-x64.dll` (约 1.2 MB)
- `mkldnn.dll` (约 31 MB)
- `mklml.dll` (约 89 MB)
- `onnxruntime.dll` (约 7.6 MB)
- `opencv_world460.dll` (约 62 MB)
- `paddle2onnx.dll` (约 3.8 MB)
- `paddle_inference.dll` (约 68 MB)

## 📥 获取依赖文件

### 方法 1: 从 PaddlePaddle 官方下载

访问 [PaddlePaddle 官网](https://www.paddlepaddle.org.cn/inference/master/guides/install/download_lib.html) 下载 PaddlePaddle C++ 推理库 (CPU 版本)。

### 方法 2: 从原仓库获取

从原始项目 [PaddlePaddle2.5-CPP-Benchmark](https://github.com/2001zzp/PaddlePaddle2.5-CPP-Benchmark) 的 `lib/` 目录中获取。

### 方法 3: 联系项目维护者

如需完整的依赖包，请联系项目维护者。

## 📁 目录结构

确保您的项目目录结构如下：

```
CTW_ocr_deploy-master/
├── lib/
│   ├── libcrypto-3-x64.dll
│   ├── libiomp5md.dll
│   ├── libssl-3-x64.dll
│   ├── mkldnn.dll
│   ├── mklml.dll
│   ├── onnxruntime.dll
│   ├── opencv_world460.dll
│   ├── paddle2onnx.dll
│   └── paddle_inference.dll
├── include/
├── ocr_v3/
└── ...
```

## ✅ 验证安装

放置好依赖文件后，使用 CMake 构建项目：

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

如果编译成功，说明依赖文件配置正确。
