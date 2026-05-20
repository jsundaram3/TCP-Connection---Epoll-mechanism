cmake_minimum_required(VERSION 3.2)
project(tcpserver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(PROJECT_SOURCES tcpserver.cpp)
set(LIB_NAME tcpserver)

add_library(${LIB_NAME} STATIC ${PROJECT_SOURCES})