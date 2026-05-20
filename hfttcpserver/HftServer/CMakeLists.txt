cmake_minimum_required(VERSION 3.2)
project(hftserver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(APP_NAME hftserver)

# All .cpp files under src/ (you can list them manually if you prefer)
set(PROJECT_SOURCES hftserver.cpp)

add_executable(${APP_NAME} ${PROJECT_SOURCES})
target_link_libraries(${APP_NAME} tcpserver)