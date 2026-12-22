# Define minimal required version of CMake.
cmake_minimum_required(VERSION "3.25")

# Project definition
project(
	PET_Mini
	VERSION 1.0
	LANGUAGES C CXX ASM
)

# Include the definition of the slc_PET_Mini target,
# which contains the content of the SLC project
include(PET_Mini.cmake)

add_executable(PET_Mini
    # Add additional sources here
)

target_include_directories(PET_Mini PUBLIC
    # Add additional include paths here
)

target_compile_definitions(PET_Mini PUBLIC
    # Add additional macros here
)

target_compile_options(PET_Mini PUBLIC
    # Set additional compiler flags here
)

target_link_options(PET_Mini PUBLIC
    # Set additional linker flags here
)

# Link with the content defined in the SLC project
target_link_libraries(PET_Mini PRIVATE
    slc
)

# Include managed project content if available
include(PET_Mini_project.cmake OPTIONAL RESULT_VARIABLE managed_project)
if(managed_project)
    message(STATUS "Using managed project content from ${managed_project}")
endif()

# Force the gcc linker command
set_target_properties(PET_Mini PROPERTIES LINKER_LANGUAGE C)

# Create .bin, .hex and .s37 artifacts after building the project
add_custom_command(TARGET PET_Mini
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_SREC_CMD} "$<TARGET_FILE:PET_Mini>" "$<TARGET_FILE_DIR:PET_Mini>/$<TARGET_FILE_BASE_NAME:PET_Mini>.s37"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_IHEX_CMD} "$<TARGET_FILE:PET_Mini>" "$<TARGET_FILE_DIR:PET_Mini>/$<TARGET_FILE_BASE_NAME:PET_Mini>.hex"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_BIN_CMD}  "$<TARGET_FILE:PET_Mini>" "$<TARGET_FILE_DIR:PET_Mini>/$<TARGET_FILE_BASE_NAME:PET_Mini>.bin" 
)

# Run post-build pipeline to perform additional post-processing
if(post_build_command)
add_custom_command(TARGET PET_Mini
    POST_BUILD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/..
    COMMAND ${post_build_command}
)
endif()