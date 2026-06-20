cmake_minimum_required(VERSION 3.21)

project(app LANGUAGES C CXX ASM)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS source/*.cpp source/*.c source/*.s)

# Create our target executable
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${BLOCKSDS}/libs/libnds/include/
	${BLOCKSDSEXT}/nflib/include/
)


target_link_directories(${PROJECT_NAME} PRIVATE
	${BLOCKSDSEXT}/nflib/lib/
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    nflib
)

nds_create_rom(${PROJECT_NAME}
    NAME "My DS Game"
)
