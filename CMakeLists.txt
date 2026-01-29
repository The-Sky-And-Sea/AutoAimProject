cmake_minimum_required(VERSION 3.10)
#设置c++标准
set(CXX_STANDARD_REQUIRED 11)
#查找opencv库
find_package(OpenCV REQUIRED)
#包含头文件
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${OpenCV_INCLUDE_DIRS})

file(GLOB SOURCES "src/*.cpp")

add_executable(auto_aim ${SOURCES})

target_link_libraries(auto_aim ${OpenCV_LIBS})