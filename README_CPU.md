# PaddleOCR C++ 部署 - CPU 版本分支

本分支为 CPU 版本，使用 Paddle Inference 2.5 CPU 推理库，适用于无 GPU 或不需要 GPU 加速的场景。

## 环境要求

### 必需组件

| 组件 | 版本 | 下载地址 | 安装路径 |
|------|------|---------|---------|
| CMake | ≥ 3.14 | https://cmake.org/download/ | 系统默认 |
| Visual Studio | 2019/2022 | https://visualstudio.microsoft.com/ | 系统默认 |
| Paddle Inference (CPU) | 2.5.x | [官网](#paddle-inference-下载) | `C:/work/installed/paddle_inference_2.5_cpu` |
| OpenCV | 4.6.0 | https://opencv.org/releases/ | `C:/work/installed/opencv460/opencv/` |
| OpenSSL | 3.x Win64 | https://slproweb.com/products/Win32OpenSSL.html | `C:/Program Files/OpenSSL-Win64/` |

### 不需要的组件（与 GPU 版本的区别）

- ❌ CUDA Toolkit
- ❌ cuDNN
- ❌ TensorRT
- ❌ NVIDIA GPU

## Paddle Inference 下载

访问官方下载页面：
```
https://www.paddlepaddle.org.cn/inference/v2.5/guides/install/download_lib.html#windows
```

**选择参数**：
- 操作系统: Windows
- 版本: 2.5.x（建议 2.5.2 或更高）
- 计算平台: **CPU**
- 编译器: MSVC 2019
- 数学库: **MKL**（推荐）或 OpenBLAS

**预期文件名示例**：
```
paddle_inference-win-x64-2.5.2-mkl-avx.zip
```

**解压后放置位置**：
```
C:/work/installed/paddle_inference_2.5_cpu/
```

**目录结构验证**：
```
paddle_inference_2.5_cpu/
├── paddle/
│   ├── include/
│   │   └── paddle_inference_api.h
│   └── lib/
│       ├── paddle_inference.dll
│       └── paddle_inference.lib
├── third_party/
│   ├── install/
│   │   ├── mklml/         # Intel MKL 数学库
│   │   ├── mkldnn/        # OneDNN (MKL-DNN)
│   │   ├── protobuf/
│   │   ├── glog/
│   │   ├── gflags/
│   │   ├── xxhash/
│   │   ├── zlib/
│   │   ├── onnxruntime/
│   │   └── paddle2onnx/
│   ├── boost/
│   └── eigen3/
└── version.txt
```

## OpenCV 安装

下载 OpenCV 4.6.0 Windows 版本：
```
https://github.com/opencv/opencv/releases/download/4.6.0/opencv-4.6.0-vc14_vc15.exe
```

**安装步骤**：
1. 运行自解压程序
2. 解压到 `C:/work/installed/opencv460/`
3. 确认存在以下目录结构：
```
C:/work/installed/opencv460/opencv/
├── build/
│   ├── x64/
│   │   └── vc15/
│   │       ├── bin/
│   │       └── lib/
│   ├── include/
│   └── OpenCVConfig.cmake
└── sources/
```

## OpenSSL 安装

下载 Win64 OpenSSL v3.x：
```
https://slproweb.com/products/Win32OpenSSL.html
```

选择 "Win64 OpenSSL v3.x.x" (EXE 安装包，不是 Light 版本)

**安装路径**：
```
C:/Program Files/OpenSSL-Win64/
```

安装后验证：
```
C:/Program Files/OpenSSL-Win64/
├── bin/
│   ├── openssl.exe
│   ├── libcrypto-3-x64.dll
│   └── libssl-3-x64.dll
├── include/
│   └── openssl/
└── lib/
    ├── libcrypto.lib
    └── libssl.lib
```

## 编译步骤

### 1. 配置环境变量

打开 "x64 Native Tools Command Prompt for VS 2022"，或在普通终端运行：
```cmd
"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
```

### 2. 创建构建目录

```cmd
cd D:\AI_Project\ocr_deploy-master
mkdir build
cd build
```

### 3. 运行 CMake 配置

```cmd
cmake .. -G "Visual Studio 17 2022" -A x64
```

如果需要自定义路径，可以使用：
```cmd
cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DPADDLE_LIB="C:/work/installed/paddle_inference_2.5_cpu" ^
    -DOPENCV_DIR="C:/work/installed/opencv460/opencv/" ^
    -DOPENSSL_ROOT_DIR="C:/Program Files/OpenSSL-Win64"
```

### 4. 编译项目

```cmd
cmake --build . --config Release
```

或使用 MSBuild：
```cmd
msbuild ppocr.sln /p:Configuration=Release /m
```

### 5. 运行程序

编译成功后，可执行文件位于：
```
build/Release/ppocr.exe
```

运行前需要将依赖的 DLL 复制到可执行文件目录，或配置环境变量。

## 与 GPU 版本的主要差异

### CMakeLists.txt 修改
```cmake
# GPU 版本
option(WITH_GPU "..." ON)
option(WITH_TENSORRT "..." ON)
SET(PADDLE_LIB "C:/work/installed/paddle_inference_2.5_gpu" ...)

# CPU 版本
option(WITH_GPU "..." OFF)          # 关闭 GPU
option(WITH_TENSORRT "..." OFF)     # 关闭 TensorRT
SET(PADDLE_LIB "C:/work/installed/paddle_inference_2.5_cpu" ...)
# 注释掉 CUDA_LIB, CUDNN_LIB, TENSORRT_DIR
```

### args.h 修改
```cpp
// GPU 版本
extern constexpr auto FLAGS_use_gpu = true;

// CPU 版本
extern constexpr auto FLAGS_use_gpu = false;
```

## 性能优化建议

CPU 版本可以通过以下方式优化性能：

1. **使用 MKL 数学库**（已默认启用）
   - `option(WITH_MKL ... ON)`

2. **启用 MKLDNN (OneDNN)**（已默认启用）
   - `extern constexpr auto FLAGS_enable_mkldnn = true;`

3. **增加 CPU 线程数**
   - 在 `args.h` 中调整：
   ```cpp
   extern constexpr auto FLAGS_cpu_threads = 10;  // 根据 CPU 核心数调整
   ```

4. **批处理优化**
   - 适当增加 batch size 以充分利用 CPU 并行能力

## 运行示例

编译成功后，在 `build/Release/` 目录运行：

```cmd
ppocr.exe
```

程序将使用 `args.h` 中配置的默认参数进行推理：
- 图像路径: `C:/work/gitlab/ocr_deploy/Picture2.png`
- 检测模型: `C:/work/gitlab/ocr_deploy/ocr_v3/det`
- 分类模型: `C:/work/gitlab/ocr_deploy/ocr_v3/cls`
- 识别模型: `C:/work/gitlab/ocr_deploy/ocr_v3/rec`
- 字典文件: `C:/work/gitlab/ocr_deploy/ocr_v3/en_dict.txt`

**注意**：需要根据实际路径修改 `args.h` 中的配置。

## 常见问题

### 1. 找不到 paddle_inference.dll

**解决方案**：
- 将 `C:/work/installed/paddle_inference_2.5_cpu/paddle/lib/paddle_inference.dll` 复制到可执行文件目录
- 或添加到系统 PATH 环境变量

### 2. 找不到 MKL 相关 DLL

**解决方案**：
复制以下文件到可执行文件目录：
- `mklml.dll`
- `libiomp5md.dll`
- `mkldnn.dll`

这些文件位于：
```
C:/work/installed/paddle_inference_2.5_cpu/third_party/install/mklml/lib/
C:/work/installed/paddle_inference_2.5_cpu/third_party/install/mkldnn/lib/
```

### 3. 找不到 OpenSSL DLL

**解决方案**：
复制以下文件到可执行文件目录：
- `libcrypto-3-x64.dll`
- `libssl-3-x64.dll`

这些文件位于：
```
C:/Program Files/OpenSSL-Win64/bin/
```

或将 `C:/Program Files/OpenSSL-Win64/bin/` 添加到系统 PATH。

### 4. OpenCV DLL 错误

**解决方案**：
将 OpenCV DLL 添加到 PATH：
```
C:/work/installed/opencv460/opencv/build/x64/vc15/bin
```

或复制 `opencv_world460.dll` 到可执行文件目录。

## 分支切换

### 切换到 GPU 版本
```bash
git checkout main
```

### 切换回 CPU 版本
```bash
git checkout cpu-version
```

## 性能对比参考

| 硬件环境 | 单张图片推理时间 | 备注 |
|---------|----------------|------|
| GPU (RTX 3090 Ti) | ~20ms | GPU 版本 |
| CPU (Intel i7-12700K, 12核) | ~150ms | CPU 版本，10线程 |
| CPU (Intel i5-10400, 6核) | ~280ms | CPU 版本，6线程 |

*以上数据仅供参考，实际性能取决于具体硬件和图片复杂度*

## 技术支持

- PaddleOCR 官方文档: https://github.com/PaddlePaddle/PaddleOCR
- Paddle Inference 文档: https://www.paddlepaddle.org.cn/inference/master/guides/introduction/index_intro.html

## 更新日志

- 2024-02-04: 创建 CPU 版本分支
  - 关闭 GPU 和 TensorRT 支持
  - 更新 Paddle Inference 路径为 CPU 版本
  - 移除 CUDA/cuDNN/TensorRT 依赖
