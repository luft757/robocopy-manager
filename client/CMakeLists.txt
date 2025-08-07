cmake_minimum_required(VERSION 3.15)
project(RobocopyClient)

set(CMAKE_CXX_STANDARD 17)

# Windows-specific settings
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-D_SCL_SECURE_NO_WARNINGS)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

find_package(Boost REQUIRED COMPONENTS system)

add_executable(RobocopyClient
    RobocopyClient.cpp
    ServiceInstaller.cpp
)

target_link_libraries(RobocopyClient 
    ${Boost_LIBRARIES}
    ws2_32
    advapi32
)

target_include_directories(RobocopyClient PRIVATE ${Boost_INCLUDE_DIRS})