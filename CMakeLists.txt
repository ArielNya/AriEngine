cmake_minimum_required(VERSION 3.16)
project(AriEngine C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# Set C standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Find system libraries
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# 2. Gather your C source files (including glad.c)
file(GLOB_RECURSE SOURCES
"src/*.c"
"src/*.cpp"
)



# 3. Define the executable
add_executable(${PROJECT_NAME} ${SOURCES})

add_custom_command(TARGET AriEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_SOURCE_DIR}/src/fragment.glsl"
    "$<TARGET_FILE_DIR:AriEngine>/fragment.glsl"
)


# 4. Point to your header files (glad, KHR, and your own headers)
target_include_directories(${PROJECT_NAME} PRIVATE include)

# 5. Link OpenGL, GLFW, dynamic loader (dl), and math (m)
target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
    glfw
    ${CMAKE_DL_LIBS}
    m
)

