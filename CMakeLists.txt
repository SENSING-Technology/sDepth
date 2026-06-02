cmake_minimum_required(VERSION 3.10)
project(sDepth_Demo)
set(CMAKE_CXX_STANDARD 17)

# ================================
# Include directories
# ================================
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include             
    # ${CMAKE_CURRENT_SOURCE_DIR}/include/opencv4    
)

# ================================
# Library directories
# ================================
link_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/lib                 
    # ${CMAKE_CURRENT_SOURCE_DIR}/lib/opencv          
)

find_package(OpenCV REQUIRED)
if(NOT OpenCV_FOUND)
    message(FATAL_ERROR "OpenCV not found!")
endif()
message(STATUS "Found OpenCV: ${OpenCV_LIBS}")

# ================================
# Build executable
# ================================
add_executable(sDepth_Demo sample/main.cpp)

# ================================
# Link libraries
# ================================
target_link_libraries(sDepth_Demo
    sDepth          
    ${OpenCV_LIBS}
)

set(DEMO_OUTPUT_DIR "${CMAKE_BINARY_DIR}/../bin")
set_target_properties(sDepth_Demo PROPERTIES
    BUILD_RPATH "\$ORIGIN/../lib:\$ORIGIN/../lib/opencv"
    INSTALL_RPATH "\$ORIGIN/../lib:\$ORIGIN/../lib/opencv"
    RUNTIME_OUTPUT_DIRECTORY ${DEMO_OUTPUT_DIR}
)