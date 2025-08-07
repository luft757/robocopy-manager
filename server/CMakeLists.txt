cmake_minimum_required(VERSION 3.15)
project(RobocopyServer)

set(CMAKE_CXX_STANDARD 17)

# Windows-specific settings
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-D_SCL_SECURE_NO_WARNINGS)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

find_package(Boost REQUIRED COMPONENTS system)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/dependencies)

# Add SQLite3 source files
set(SQLITE_SOURCES
    dependencies/sqlite3.c
)

# Server source files
set(SERVER_SOURCES
    ServerMain.cpp
    RobocopyServer.cpp
    Database.cpp
    ${SQLITE_SOURCES}
)

add_executable(RobocopyServer ${SERVER_SOURCES})

# Link libraries
target_link_libraries(RobocopyServer
    ${Boost_LIBRARIES}
    ws2_32
)

# Compiler definitions for SQLite
target_compile_definitions(RobocopyServer PRIVATE
    SQLITE_ENABLE_FTS5
    SQLITE_ENABLE_JSON1
)

target_include_directories(RobocopyServer PRIVATE 
    ${Boost_INCLUDE_DIRS}
    dependencies
)