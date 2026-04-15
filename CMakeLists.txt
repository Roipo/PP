# CHANGED from commit 3edce12: Complete build system overhaul for Linux
# Original: Used precompiled OpenMesh libraries and Windows commercial PARDISO DLL
# Now: Build OpenMesh from source and use Intel MKL PARDISO on Linux
cmake_minimum_required(VERSION 3.10)
project(PP_proj)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Eigen and Project Includes
include_directories(${PROJECT_SOURCE_DIR}/Include)

# CHANGED: Switched from commercial PARDISO (libpardiso600-WIN-X86-64.dll) to Intel MKL PARDISO
# MKL (Intel Math Kernel Library)
find_library(MKL_INTEL_LP64 mkl_intel_lp64)
find_library(MKL_SEQUENTIAL mkl_sequential)
find_library(MKL_CORE mkl_core)
find_path(MKL_INCLUDE_DIR mkl.h PATHS /usr/include/mkl /opt/intel/mkl/include)

set(MKL_LIBS ${MKL_INTEL_LP64} ${MKL_SEQUENTIAL} ${MKL_CORE})

if(NOT MKL_INTEL_LP64)
    message(WARNING "Could not find MKL libraries. Building might fail.")
endif()
if(MKL_INCLUDE_DIR)
    include_directories(${MKL_INCLUDE_DIR})
endif()

# CHANGED: Build OpenMesh from source instead of using precompiled libraries
# Original used: ${PROJECT_SOURCE_DIR}/Library/libOpenMeshTools.a and libOpenMeshCore.a
# OpenMesh Core Sources
set(OPENMESH_CORE_SRC
    Include/OpenMesh/Core/IO/writer/VTKWriter.cc
    Include/OpenMesh/Core/IO/writer/BaseWriter.cc
    Include/OpenMesh/Core/IO/writer/PLYWriter.cc
    Include/OpenMesh/Core/IO/writer/OMWriter.cc
    Include/OpenMesh/Core/IO/writer/OFFWriter.cc
    Include/OpenMesh/Core/IO/writer/OBJWriter.cc
    Include/OpenMesh/Core/IO/writer/STLWriter.cc
    Include/OpenMesh/Core/IO/IOManager.cc
    Include/OpenMesh/Core/IO/OMFormat.cc
    Include/OpenMesh/Core/IO/BinaryHelper.cc
    Include/OpenMesh/Core/IO/reader/STLReader.cc
    Include/OpenMesh/Core/IO/reader/OBJReader.cc
    Include/OpenMesh/Core/IO/reader/OMReader.cc
    Include/OpenMesh/Core/IO/reader/PLYReader.cc
    Include/OpenMesh/Core/IO/reader/BaseReader.cc
    Include/OpenMesh/Core/IO/reader/OFFReader.cc
    Include/OpenMesh/Core/Mesh/BaseKernel.cc
    Include/OpenMesh/Core/Mesh/TriConnectivity.cc
    Include/OpenMesh/Core/Mesh/PolyConnectivity.cc
    Include/OpenMesh/Core/Mesh/ArrayKernel.cc
    Include/OpenMesh/Core/System/omstream.cc
    Include/OpenMesh/Core/Utils/BaseProperty.cc
    Include/OpenMesh/Core/Utils/Endian.cc
    Include/OpenMesh/Core/Utils/RandomNumberGenerator.cc
)

# OpenMesh Tools Sources
set(OPENMESH_TOOLS_SRC
    Include/OpenMesh/Tools/VDPM/VHierarchyNodeIndex.cc
    Include/OpenMesh/Tools/VDPM/VFront.cc
    Include/OpenMesh/Tools/VDPM/VHierarchyWindow.cc
    Include/OpenMesh/Tools/VDPM/ViewingParameters.cc
    Include/OpenMesh/Tools/VDPM/VHierarchy.cc
    Include/OpenMesh/Tools/Decimater/Observer.cc
    Include/OpenMesh/Tools/Utils/Timer.cc
    Include/OpenMesh/Tools/Utils/Gnuplot.cc
    Include/OpenMesh/Tools/Utils/conio.cc
)

add_library(OpenMeshCore STATIC ${OPENMESH_CORE_SRC})
add_library(OpenMeshTools STATIC ${OPENMESH_TOOLS_SRC})

# CHANGED: Define OM_STATIC_BUILD at build level instead of in MeshDefinition.h
# This is cleaner and allows proper isolation of compilation flags
target_compile_definitions(OpenMeshCore PUBLIC OM_STATIC_BUILD)
target_compile_definitions(OpenMeshTools PUBLIC OM_STATIC_BUILD)

# My Library
add_library(mylib STATIC
    src/Parafun.cpp
    src/MeshDefinition.cpp
    src/PardisoSolver.cpp
)

target_link_libraries(mylib PUBLIC OpenMeshCore OpenMeshTools ${MKL_LIBS} pthread dl m)

# Main Executable
add_executable(PP src/main_cmd.cpp)
target_link_libraries(PP mylib)
