cmake_minimum_required(VERSION 3.10)
project(ArucoDetection)

find_package(OpenCV REQUIRED)

add_executable(generate src/generate.cpp)
add_executable(detect src/detect.cpp)
add_executable(generate_board src/generate_board.cpp)
add_executable(calibrate src/calibrate.cpp)
add_executable(pose src/pose.cpp)

target_link_libraries(generate ${OpenCV_LIBS})
target_link_libraries(detect ${OpenCV_LIBS})
target_link_libraries(generate_board ${OpenCV_LIBS})
target_link_libraries(calibrate ${OpenCV_LIBS})
target_link_libraries(pose ${OpenCV_LIBS})