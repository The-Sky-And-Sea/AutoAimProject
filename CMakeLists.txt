cmake_minimum_required(3.1.0)
#设置c++标准
set(CXX_STANDARD_REQUIRED 11)
#查找opencv库
find_package(OpenCV REQUIRED)
#包含头文件
include_directories(${PROJECT_SOURCE_DIR}/include)