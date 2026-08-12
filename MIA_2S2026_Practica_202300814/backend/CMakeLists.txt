cmake_minimum_required(VERSION 3.10)
project(ext2_analyzer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# httplib necesita threads para el servidor
find_package(Threads REQUIRED)

include_directories(include)

add_executable(servidor
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/validador.cpp
    src/commands/mkdisk.cpp
    src/commands/rmdisk.cpp
    src/commands/fdisk.cpp
    src/commands/mount.cpp
    src/commands/mkfs.cpp
    src/commands/mkusr.cpp
    src/commands/rmusr.cpp
    src/commands/mkfile.cpp
)

target_link_libraries(servidor PRIVATE Threads::Threads)
