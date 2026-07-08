cmake_minimum_required(VERSION 3.24)
project(example)

include(FetchContent)

FetchContent_Declare(sobjectizer
    URL https://github.com/Stiffstream/sobjectizer/releases/download/v5.8.5/so-5.8.5.tar.gz
    SOURCE_SUBDIR dev
)

FetchContent_Declare(spdlog
    URL https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.tar.gz
)

FetchContent_MakeAvailable(sobjectizer)
FetchContent_MakeAvailable(spdlog)

add_executable(example_msg
    src/MainMsg.cpp
    src/Datastore.cpp
    src/Toilet.cpp
    src/msg_waste_mgr/WasteManager.cpp
)

add_executable(example_coroutine
    src/MainCoroutine.cpp
    src/Datastore.cpp
    src/Toilet.cpp
    src/coroutine_waste_mgr/WasteManager.cpp
)

set_property(TARGET example_coroutine PROPERTY CXX_STANDARD 20)
set_property(TARGET example_msg PROPERTY CXX_STANDARD 20)

target_link_libraries(example_msg PRIVATE sobjectizer::StaticLib spdlog)
target_link_libraries(example_coroutine PRIVATE sobjectizer::StaticLib spdlog)