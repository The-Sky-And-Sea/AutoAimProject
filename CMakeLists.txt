cmake_minimum_required(VERSION 3.10)
#项目名称
project(auto_aim)
#设置c++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#设置opencv路径并查找
set(OpenCV_DIR "D:/opencv/build/x64/mingw")
#查找opencv库
find_package(OpenCV REQUIRED)
#包含头文件
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${OpenCV_INCLUDE_DIRS})

#源文件和目标
file(GLOB SOURCES "src/*.cpp")
#可执行文件
add_executable(auto_aim ${SOURCES})
#opencv库文件
target_link_libraries(auto_aim ${OpenCV_LIBS})

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)