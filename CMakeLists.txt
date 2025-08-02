project(wasmc++)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -m64")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB INTERPRETER ${CMAKE_CURRENT_SOURCE_DIR}/interpreter/*.c)
file(GLOB MODULE ${CMAKE_CURRENT_SOURCE_DIR}/module/*.c)
file(GLOB UTILS ${CMAKE_CURRENT_SOURCE_DIR}/utils/*.c)
file(GLOB SECTIONS ${CMAKE_CURRENT_SOURCE_DIR}/sections/*.c)
file(GLOB MEMORY ${CMAKE_CURRENT_SOURCE_DIR}/memory/*.c)

set(SOURCES
        ${INTERPRETER}
        ${MODULE}
        ${UTILS}
        ${SECTIONS}
        ${MEMORY})

add_executable(wasmc ${SOURCES} ./main.c)
target_link_libraries(wasmc m dl)