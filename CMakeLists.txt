cmake_minimum_required(VERSION 3.28)
project(main LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(FETCHCONTENT_FULLY_DISCONNECTED ON CACHE BOOL "Disable network downloads")

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(${PROJECT_NAME}
    src/main.cpp
    ./src/helpers.cpp
    ./src/slides_main.cpp
    ./src/ui/shapes/basicShape.cpp
    ./src/SlideSystem/Presentation.cpp


    ./lib/C++_LIBS/Interpolated/Interpolated.cpp
)
# include headers sources
target_include_directories(${PROJECT_NAME} PRIVATE "${PROJECT_SOURCE_DIR}")

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O1 -g -fno-omit-frame-pointer")

# link sfml libs
set(SFML_LIBS SFML::Graphics SFML::Window SFML::System)
target_link_libraries(${PROJECT_NAME} PRIVATE ${SFML_LIBS})

# set optimizer flag for sfml libraries
set_target_properties(sfml-graphics PROPERTIES COMPILE_OPTIONS "-O3")
set_target_properties(sfml-window   PROPERTIES COMPILE_OPTIONS "-O3")
set_target_properties(sfml-system   PROPERTIES COMPILE_OPTIONS "-O3")

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
