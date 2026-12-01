cmake_minimum_required(VERSION 3.10)
project(polyglot_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontrar bibliotecas
find_library(oatpp)
find_library(oatpp-postgresql)
find_library(oatpp-swagger)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(${PROJECT_NAME}
    App.cpp
)

link_libraries(${PROJECT_NAME}
    Oat++::oatpp
    Oat++::oatpp-postgresql
    Oat++::oatpp-swagger
)