cmake_minimum_required(VERSION 3.24)
project(NBody LANGUAGES CXX CUDA)

add_library(nbody_objects OBJECT src/nbody.cu)
target_compile_features(nbody_objects PRIVATE cuda_std_17)
add_executable(nbody $<TARGET_OBJECTS:nbody_objects>)
set_target_properties(nbody PROPERTIES LINKER_LANGUAGE CUDA)

add_custom_target(run
    COMMAND "$<TARGET_FILE:nbody>"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    DEPENDS nbody
    USES_TERMINAL
    VERBATIM)
