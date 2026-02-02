cmake_minimum_required(VERSION 3.14)

project(VisionPipeline VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(${PROJECT_NAME} src/main.cpp src/camera.cpp)

find_package(OpenCV REQUIRED)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(${PROJECT_NAME}
    ${OpenCV_LIBS}
)