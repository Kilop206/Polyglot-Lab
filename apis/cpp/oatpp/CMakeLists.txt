set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_INCLUDES OFF CACHE BOOL "" FORCE)
set(CMAKE_C_USE_RESPONSE_FILE_FOR_INCLUDES OFF CACHE BOOL "" FORCE)

cmake_minimum_required(VERSION 3.10)
project(polyglot_lab CXX)

set(CMAKE_CXX_STANDARD 17)

# Busca os pacotes instalados no sistema
list(APPEND CMAKE_PREFIX_PATH "C:/oatpp/install" "C:/Anaconda/Library")
find_package(oatpp 1.4.0 REQUIRED)
find_package(oatpp-swagger 1.4.0 REQUIRED)
find_package(oatpp-postgresql 1.4.0 REQUIRED)

# Define o executável com arquivos .cpp
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})

# Inclui os diretórios de cabeçalhos
target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${oatpp_INCLUDE_DIRS}
    ${oatpp-swagger_INCLUDE_DIRS}
    ${oatpp-postgresql_INCLUDE_DIRS}
)

# Define o caminho dos arquivos estáticos do Swagger UI
add_definitions(
    -DOATPP_SWAGGER_RES_PATH="/usr/local/include/oatpp-1.3.0/bin/oatpp-swagger/res"
)

# Linka as bibliotecas do Oat++ ao executável
target_link_libraries(${PROJECT_NAME}
    PUBLIC oatpp::oatpp
    PUBLIC oatpp::oatpp-swagger
    PUBLIC oatpp::oatpp-postgresql
)
