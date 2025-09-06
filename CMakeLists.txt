cmake_minimum_required(VERSION 3.10)

project(virtual-file-system VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_SHARED_LIBS "Build shared libraries (.so/.dll) instead of static (.a/.lib)" OFF)
option(BUILD_MODULE_TESTS "Build module tests" ON)

set(SOURCE_DIR src)

set(VFS_SOURCES
    ${SOURCE_DIR}/linux_iml/Directory.cpp
    ${SOURCE_DIR}/linux_iml/File.cpp
    ${SOURCE_DIR}/linux_iml/FileTree.cpp
    ${SOURCE_DIR}/linux_iml/Iterator.cpp
    ${SOURCE_DIR}/linux_iml/LinuxFileAttributes.cpp
    ${SOURCE_DIR}/LinuxFileSystem.cpp
    ${SOURCE_DIR}/_detail/DirectoryBase.cpp
    ${SOURCE_DIR}/_detail/FileBase.cpp
    ${SOURCE_DIR}/_detail/FileTreeBase.cpp
    ${SOURCE_DIR}/_detail/IteratorBase.cpp
    ${SOURCE_DIR}/windows_iml/File.cpp
    ${SOURCE_DIR}/windows_iml/Directory.cpp
    ${SOURCE_DIR}/windows_iml/FileTree.cpp
    ${SOURCE_DIR}/windows_iml/Iterator.cpp
    ${SOURCE_DIR}/windows_iml/WindowsFileAttributes.cpp
    ${SOURCE_DIR}/WindowsFileSystem.cpp
)

if(BUILD_SHARED_LIBS)
    add_library(vfs SHARED ${VFS_SOURCES})
else()
    add_library(vfs STATIC ${VFS_SOURCES})
endif()

if (BUILD_MODULE_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

target_include_directories(vfs PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)



