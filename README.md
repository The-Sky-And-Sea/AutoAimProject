## 1. 项目介绍
一个简单的装甲板灯条和数字识别项目，精度不高，添加了小模型，但是不知道为什么读取模型会失败，只能用第7次提交（使用opecv的模板识别），使用onnx的版本目前用不了

### 1.1 项目结构
```
AutoAimProject/
├── include/            
│   ├── LightBarDetector.h          
│   ├── ArmorMatcher.h        
│   └── NumberRecognizer.h       
├── src/             
│   ├── LightBarDetector.cpp       
│   ├── ArmorMatcher.cpp     
│   ├── NumberRecognizer.cpp     
│   └── main.cpp
├── models/armor_mlp_clean.onnx
├── src/             
│   ├── 1.png       
│   ├── 2.png      
│   ├── 3.png
|   ├── 4.png      
│   └── 7.png         
├── bin/   
|   ├── auto_aim.exe       
├── CMakeLists.txt      
└── README.md          
```

### 1.2 运行

安装opencv并且使用cmake用mingw编译opencv到opencv的build/x64/mingw目录中，根据位置更改cmakelists中set(OpenCV_DIR "D:/opencv/build/x64/mingw")这条指令

将要测试的视频放到doc文件下并更改main.cpp中的std::string videoPath = "../doc/test01.avi";这一行

```bash
cd build
cmake .. -G "MinGW Makefiles"

cd ../bin
./auto_aim.exe
```
