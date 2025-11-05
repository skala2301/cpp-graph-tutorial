cmake_minimum_required(VERSION 3.28)
project(HelloCPP LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.1
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

include_directories(
    ${CMAKE_SOURCE_DIR}           # Raíz del proyecto
    ${CMAKE_SOURCE_DIR}/include   # Carpeta de headers
    ${CMAKE_SOURCE_DIR}/lib      # Si tienes librerías propias
)

file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "lib/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})
#add_executable(hello src/main.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_link_libraries(${PROJECT_NAME} PRIVATE SFML::Graphics)
