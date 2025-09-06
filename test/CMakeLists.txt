find_package(GTest REQUIRED)

set(TEST_SOURCES
    linux_iml/LinuxFile.cpp
    linux_iml/LinuxDirectory.cpp
    linux_iml/LinuxFileTree.cpp
    windows_iml/WindowsFileTree.cpp
    windows_iml/WindowsFile.cpp
    windows_iml/WindowsDirectory.cpp
    LinuxFileSystem.cpp
    WindowsFileSystem.cpp
)

add_executable(vfs_tests ${TEST_SOURCES})

target_link_libraries(vfs_tests PRIVATE
    vfs
    GTest::gtest_main
    GTest::gmock
)

target_include_directories(vfs_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

include(GoogleTest)

gtest_discover_tests(vfs_tests)
