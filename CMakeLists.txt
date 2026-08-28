cmake_minimum_required(VERSION 3.12)

set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(async VERSION ${PROJECT_VERSION})

find_package(Threads REQUIRED)

# --- библиотека: libasync.so ---
add_library(async SHARED
        src/async.cpp
        src/accumulator.cpp
        src/worker.cpp
        src/queue_publisher.cpp
        include/async.h
        src/accumulator.h
        src/i_observer.h
        src/block.h
        src/thread_safe_queue.hpp
        src/worker.h
        src/queue_publisher.h
        src/worker_system.hpp
)

target_include_directories(async
        PUBLIC  include      # async.h виден демо и внешнему коду
        PRIVATE src          # внутренние заголовки — только для самой либы
)

set_target_properties(async PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_compile_features(async PUBLIC cxx_std_17)
target_link_libraries(async PRIVATE Threads::Threads)

add_executable(async_demo demo/main.cpp)
target_link_libraries(async_demo PRIVATE async)

add_executable(async_stress demo/stress.cpp)
target_link_libraries(async_stress PRIVATE async)

# --- предупреждения на оба таргета ---
foreach(t async async_demo)
    if(MSVC)
        target_compile_options(${t} PRIVATE /W4)
    else()
        target_compile_options(${t} PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
endforeach()

# --- установка ---
install(TARGETS async      LIBRARY DESTINATION lib)
install(TARGETS async_demo RUNTIME DESTINATION bin)
install(FILES include/async.h DESTINATION include)

# --- CPack ---
set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_NAME async)
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT evgeniy.retc@gmail.com)
include(CPack)