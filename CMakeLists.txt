cmake_minimum_required(VERSION 3.10)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("parallel_astar")

add_executable(parallel_astar
    "parallel_astar.cpp"
    "grid.cpp"
    "astar_single.cpp"
    "thread_pool.cpp"
    "astar_parallel.cpp"
)

set_property(TARGET parallel_astar PROPERTY CXX_STANDARD 17)

find_package(Threads REQUIRED)
target_link_libraries(parallel_astar PRIVATE Threads::Threads)