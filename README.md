# Binocular Depth Estimation SDK

This project is a binocular depth estimation SDK based on C++ and TensorRT, running on NVIDIA Jetson Orin platform or the NVIDIA Jetson Thor platform.

## Dependencies

- **JetPack 6.1+**:
  - **CUDA 12.6**
  - **TensorRT 10.3** 
  - **OpenCV 4.8+** 
- **C++17** compiler (g++)
- **CMake 3.16+**

## File Structure

```
sDepth/
├── CMakeLists.txt
├── README.md
├── app/
│   ├── orin/
│   └── thor/
│       ├── S36/
│       └── S56/
├── config/
│   ├── stereo_calibration.json
│   └── stereodepth.enc
├── include/
│   ├── opencv4/
│   ├── SG_StereoDepth_api.h
│   └── SG_StereoDepth_def.h
│── lib/
│   ├── opencv/
│   └── libsDepth.so
│── picture/
│   ├── left0000.png
│   └── right0000.png
│
└── samples/
    └── main.cpp

```

## Quick Start

### 1. Install System Dependencies

```bash
sudo apt update
sudo apt install cmake build-essential
```

### 2. Manual Build

   ```bash
   cd sDepth
   mkdir build
   cd build
   cmake ..
   make -j$(nproc)
   ```

## Compilation Output

The executable program is generated in the `sDepth/build` directory:

```bash
demo 
```

## Run Example

```bash
./demo <keyfile_name>
```

- **`<keyfile_name>`**: Model license file, please contact business for it (business email: `<qah@sensing-world.com>`)

## Run APP
The stereo_depth app supports is compatible with Sensing's S36 and S56 binocular cameras.Click here for the relevant drivers:https://github.com/SENSING-Technology/nvidia-jetson-camera-drivers.
To obtain the required driver for your platform, please contact our technical support team: [<font style="color:rgb(68, 147, 248);">Sales@sensing-world.com</font>](mailto:Sales@sensing-world.com)
```bash

cd app/thor/S56
chmod +x stereo_depth_app
cp ../stereodepth.enc .
cp <keyfile_name> .
#Make sure the .enc and the .key files are in the current directory
./stereo_depth_app stereodepth stereo_calibration.json 
```
The application uses `/dev/video4` and `/dev/video5` as the default video device nodes.  
Please ensure that the camera driver is properly loaded before launching the program.

If your camera is assigned to different device nodes, you can specify them using the following command:
```bash
./stereo_depth_app stereodepth stereo_calibration.json --left-cam /dev/video0 --right-cam /dev/video1
```