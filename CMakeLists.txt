# Equinox-Logger 2.1.1
# Author: Janusz Wolak
# Copyright (C) 2026

#------------------------------------------------------------------------------------------
#                                cmake settings
#------------------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.22.1)

#------------------------------------------------------------------------------------------
#                                Project settings
#------------------------------------------------------------------------------------------
project(EquinoxLogger)

set(LIB_MAJOR_VERSION "2")
set(LIB_MINOR_VERSION "1")
set(LIB_PATCH_VERSION "1")
set(LIB_VERSION_STRING "${LIB_MAJOR_VERSION}.${LIB_MINOR_VERSION}.${LIB_PATCH_VERSION}")

message(STATUS "Processing CMakeLists.txt for: " ${PROJECT_NAME} " " ${LIB_VERSION_STRING})
message(STATUS "CMAKE_SOURCE_DIR:	" ${CMAKE_SOURCE_DIR})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#------------------------------------------------------------------------------------------
#                                Project options
#------------------------------------------------------------------------------------------

option(EQUINOX_LOGGER_TESTS         "Build tests"           ON)
option(EQUINOX_LOGGER_EXAMPLES      "Build examples"        ON)
option(EQUINOX_LOGGER_BUILD_SHARED  "Build shared lib"      OFF)
option(EQUINOX_LOGGER_BUILD_STATIC  "Build static lib"      ON)

add_library(EquinoxLoggerFmt STATIC src/Fmt.cpp)
set_target_properties(EquinoxLoggerFmt PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    OUTPUT_NAME fmt
)
target_include_directories(EquinoxLoggerFmt PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/fmt/include")

#------------------------------------------------------------------------------------------
#                                Compiler flags
#------------------------------------------------------------------------------------------

# Set default build type to Release if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
    message(STATUS "Build type not specified. Defaulting to Release")
endif()

# Debug flags: Include symbols, no optimization, extra warnings
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -pedantic"
    CACHE STRING "Debug C++ compiler flags" FORCE)

# Release flags: Optimize for performance, strip symbols, extra warnings
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG -Wall -Wextra"
    CACHE STRING "Release C++ compiler flags" FORCE)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler flags (Debug):   ${CMAKE_CXX_FLAGS_DEBUG}")
message(STATUS "C++ compiler flags (Release): ${CMAKE_CXX_FLAGS_RELEASE}")

#------------------------------------------------------------------------------------------
#                                Project api
#------------------------------------------------------------------------------------------
set(EQUINOX_LOGGER_API
	${CMAKE_CURRENT_SOURCE_DIR}/api
)

#------------------------------------------------------------------------------------------
#                                Project include
#------------------------------------------------------------------------------------------
set(EQUINOX_LOGGER_INCLUDE
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

#------------------------------------------------------------------------------------------
#                                Project source
#------------------------------------------------------------------------------------------
set(EQUINOX_LOGGER_SRC
	${CMAKE_CURRENT_SOURCE_DIR}/src/EquinoxLoggerEngine.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/EquinoxLoggerEngineImpl.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/EquinoxLogger.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/AsyncLogQueue.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/TimestampProducer.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/ConsoleLogsProducer.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/FileLogsProducer.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/AsyncLogQueueEngine.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/ColorFormatter.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/ConfigFileProvider.cpp
)

#------------------------------------------------------------------------------------------
#                                Project target
#------------------------------------------------------------------------------------------
if (EQUINOX_LOGGER_BUILD_SHARED)
	add_library(EquinoxLogger SHARED ${EQUINOX_LOGGER_SRC})
	target_include_directories(EquinoxLogger
		PUBLIC
			${EQUINOX_LOGGER_INCLUDE}
			${EQUINOX_LOGGER_API}
		PRIVATE
			${EQUINOX_LOGGER_INCLUDE}
			${EQUINOX_LOGGER_API}
	)
	target_link_libraries(EquinoxLogger PRIVATE EquinoxLoggerFmt)
	target_compile_definitions(EquinoxLogger PUBLIC EQUINOX_SHARED_SHARED_LIB)
	set(EQUINOX_LOGGER_LIBRARY_FILENAME "${CMAKE_SHARED_LIBRARY_PREFIX}EquinoxLogger${CMAKE_SHARED_LIBRARY_SUFFIX}")
endif()

if (EQUINOX_LOGGER_BUILD_STATIC)
	add_library(EquinoxLogger STATIC ${EQUINOX_LOGGER_SRC})
	target_include_directories(EquinoxLogger
		PUBLIC
			${EQUINOX_LOGGER_INCLUDE}
			${EQUINOX_LOGGER_API}
		PRIVATE
			${EQUINOX_LOGGER_INCLUDE}
			${EQUINOX_LOGGER_API}
	)
	target_link_libraries(EquinoxLogger PRIVATE EquinoxLoggerFmt)
	set(EQUINOX_LOGGER_LIBRARY_FILENAME "${CMAKE_STATIC_LIBRARY_PREFIX}EquinoxLogger${CMAKE_STATIC_LIBRARY_SUFFIX}")
endif()
target_compile_features(EquinoxLogger PUBLIC cxx_std_17)

#------------------------------------------------------------------------------------------
#                                Project tests
#------------------------------------------------------------------------------------------
if(EQUINOX_LOGGER_TESTS)
	add_subdirectory(tests)
endif(EQUINOX_LOGGER_TESTS)

#------------------------------------------------------------------------------------------
#                                Project examples
#------------------------------------------------------------------------------------------
if(EQUINOX_LOGGER_EXAMPLES)
	add_subdirectory(examples)
endif(EQUINOX_LOGGER_EXAMPLES)

#------------------------------------------------------------------------------------------
#                                Project install
#------------------------------------------------------------------------------------------
install(FILES ${EQUINOX_LOGGER_API}/EquinoxLogger.h
              ${EQUINOX_LOGGER_API}/EquinoxLogger.hpp
              ${EQUINOX_LOGGER_API}/EquinoxLoggerCommon.h
              ${EQUINOX_LOGGER_API}/EquinoxLoggerEngine.h
              ${EQUINOX_LOGGER_API}/EquinoxLoggerMacros.h
        DESTINATION include)

install(TARGETS EquinoxLogger DESTINATION lib)
if(EQUINOX_LOGGER_BUILD_STATIC)
	install(TARGETS EquinoxLoggerFmt ARCHIVE DESTINATION lib/EquinoxLogger)
endif()
configure_file(EquinoxLoggerConfig.cmake "${CMAKE_CURRENT_BINARY_DIR}/EquinoxLoggerConfig.cmake" @ONLY)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/EquinoxLoggerConfig.cmake" DESTINATION lib/cmake/EquinoxLogger)


