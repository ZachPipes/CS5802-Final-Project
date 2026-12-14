cmake_minimum_required(VERSION 3.24)

# From the project root: cmake -P CMakeLists.txt compile|build|run|all
# Script mode keeps the same environment for configuration and the Ninja build.
if(CMAKE_SCRIPT_MODE_FILE)
    set(action "${CMAKE_ARGV3}")
    set(root "${CMAKE_CURRENT_LIST_DIR}")
    set(out "${root}/build/nbody")

    if(action STREQUAL "run")
        if(NOT EXISTS "${out}/nbody.exe")
            message(FATAL_ERROR "No executable yet. Build the project first.")
        endif()
        execute_process(COMMAND "${out}/nbody.exe" WORKING_DIRECTORY "${root}"
                        COMMAND_ERROR_IS_FATAL ANY)
        return()
    elseif(action STREQUAL "compile")
        set(target nbody_objects)
    elseif(action STREQUAL "build")
        set(target nbody)
    elseif(action STREQUAL "all")
        set(target run)
    else()
        message(FATAL_ERROR "Usage: cmake -P CMakeLists.txt compile|build|run|all")
    endif()

    set(vs "C:/Program Files/Microsoft Visual Studio/18/Community")
    set(msvc "${vs}/VC/Tools/MSVC")
    set(sdk "C:/Program Files (x86)/Windows Kits/10")
    set(version "10.0.26100.0")
    set(inc "${sdk}/Include/${version}")
    set(lib "${sdk}/Lib/${version}")
    set(cmake "${vs}/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe")

    # CUDA 13.1 accepts MSVC 14.40. Only 14.50 has the x64 runtime here.
    set(ENV{PATH} "${msvc}/14.40.33807/bin/Hostx64/x64;${sdk}/bin/${version}/x64;$ENV{USERPROFILE}/.dev/ninja;$ENV{PATH}")
    set(ENV{INCLUDE} "${msvc}/14.40.33807/include;${vs}/VC/Auxiliary/VS/include;${inc}/ucrt;${inc}/um;${inc}/shared;${inc}/winrt;${inc}/cppwinrt")
    set(ENV{LIB} "${msvc}/14.50.35717/lib/x64;${lib}/ucrt/x64;${lib}/um/x64")

    execute_process(COMMAND "${cmake}" -S "${root}" -B "${out}" -G Ninja
                    COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND "${cmake}" --build "${out}" --target "${target}"
                    COMMAND_ERROR_IS_FATAL ANY)
    return()
endif()

set(CMAKE_BUILD_TYPE Release)
set(CMAKE_TRY_COMPILE_CONFIGURATION Release)
set(CMAKE_CUDA_ARCHITECTURES 86) # RTX 3060
project(NBody LANGUAGES CXX CUDA)

add_library(nbody_objects OBJECT src/nbody.cu)
target_compile_features(nbody_objects PRIVATE cuda_std_17)
target_compile_options(nbody_objects PRIVATE --use-local-env)
add_executable(nbody $<TARGET_OBJECTS:nbody_objects>)
set_target_properties(nbody PROPERTIES LINKER_LANGUAGE CUDA)

add_custom_target(run
    COMMAND "$<TARGET_FILE:nbody>"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    DEPENDS nbody
    USES_TERMINAL
    VERBATIM)

