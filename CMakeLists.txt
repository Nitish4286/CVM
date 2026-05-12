cmake_minimum_required(VERSION 3.14)
project(cvm++ VERSION 1.0.0 LANGUAGES CXX)

# ── Language standard ──────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Compiler warnings ──────────────────────────────────────────────────────────
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ── Sources ────────────────────────────────────────────────────────────────────
file(GLOB SOURCES "src/*.cpp")

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(cvm ${SOURCES})

target_include_directories(cvm PRIVATE src)

# ── Install (optional) ────────────────────────────────────────────────────────
install(TARGETS cvm RUNTIME DESTINATION bin)
