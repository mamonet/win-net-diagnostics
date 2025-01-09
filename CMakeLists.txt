# final repo path: CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(device_poller CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_GENERATOR)
    set(CMAKE_GENERATOR "Ninja" CACHE INTERNAL "")
endif()
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# deps come from the toolchain (vcpkg/conan); we only reference them.
find_package(cppzmq CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS program_options)

# engine sources + the no-hardware stub instrument.
file(GLOB_RECURSE POLLER_SRC CONFIGURE_DEPENDS src/*.cpp)
list(APPEND POLLER_SRC stub/fake_instrument.cpp)

add_executable(device-poller ${POLLER_SRC})
target_include_directories(device-poller PRIVATE src)
target_link_libraries(device-poller
    PRIVATE
        cppzmq
        nlohmann_json::nlohmann_json
        spdlog::spdlog
        Boost::program_options)
