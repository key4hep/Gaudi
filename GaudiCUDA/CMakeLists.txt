# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiCUDA subdirectory
# Build libraries

find_package(CUDAToolkit REQUIRED)

# The library should not have a public dependency on CUDA, to avoid clients
# who don't want to build/use CUDA to have to have it in their build


gaudi_add_library(GaudiCUDALib
                  SOURCES src/CUDAStream.cpp
                  LINK
                    PUBLIC  GaudiKernel
                            Boost::headers
                            Boost::fiber
                    PRIVATE CUDA::cudart
)

gaudi_add_module(GaudiCUDA
                  SOURCES src/GPUCruncher.cpp
                          src/GPUCruncher.cu
                          src/CUDADeviceArray.cpp
                          src/NVTXAuditor.cpp
                  LINK GaudiKernel
                       GaudiCUDALib
                       Boost::headers
                       Boost::fiber
                       CUDA::cudart
                       CUDA::nvtx3
                       TBB::tbb
)
