# Equinox-Logger 2.1.1
# Author: Janusz Wolak
# Copyright (C) 2026

cmake_minimum_required(VERSION 3.22.1)

set(PROJECT_NAME EquinoxLoggerTests.x86)
project(${PROJECT_NAME})

message(STATUS "Processing CMakeLists.txt for: " ${PROJECT_NAME} " " ${LIB_VERSION_STRING})
message(STATUS "CMAKE_SOURCE_DIR:	" ${CMAKE_SOURCE_DIR})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EQUINOX_GOOGLETEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../ThirdParty/googletest")
if(NOT EXISTS "${EQUINOX_GOOGLETEST_DIR}/include/gtest/gtest.h" OR
   NOT EXISTS "${EQUINOX_GOOGLETEST_DIR}/include/gmock/gmock.h")
    message(FATAL_ERROR "GoogleTest and GoogleMock headers not found in ${EQUINOX_GOOGLETEST_DIR}/include")
endif()

find_package(Threads REQUIRED)

foreach(library IN ITEMS gtest gmock gtest_main)
    foreach(configuration IN ITEMS Debug Release)
        if(NOT EXISTS "${EQUINOX_GOOGLETEST_DIR}/x64/${configuration}/lib${library}.a")
            message(FATAL_ERROR "Missing ${EQUINOX_GOOGLETEST_DIR}/x64/${configuration}/lib${library}.a")
        endif()
    endforeach()

    add_library(EquinoxTest_${library} STATIC IMPORTED)
    set_target_properties(EquinoxTest_${library} PROPERTIES
        IMPORTED_CONFIGURATIONS "DEBUG;RELEASE"
        IMPORTED_LOCATION_DEBUG "${EQUINOX_GOOGLETEST_DIR}/x64/Debug/lib${library}.a"
        IMPORTED_LOCATION_RELEASE "${EQUINOX_GOOGLETEST_DIR}/x64/Release/lib${library}.a"
        MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release
        MAP_IMPORTED_CONFIG_MINSIZEREL Release
        INTERFACE_INCLUDE_DIRECTORIES "${EQUINOX_GOOGLETEST_DIR}/include"
    )
endforeach()
set_property(TARGET EquinoxTest_gtest PROPERTY INTERFACE_LINK_LIBRARIES Threads::Threads)
set_property(TARGET EquinoxTest_gmock PROPERTY INTERFACE_LINK_LIBRARIES EquinoxTest_gtest)
set_property(TARGET EquinoxTest_gtest_main PROPERTY INTERFACE_LINK_LIBRARIES EquinoxTest_gtest)

set(EQUINOX_LOGGER_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/../include)
set(EQUINOX_LOGGER_API_HEADER_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/../api)
set(EQUINOX_LOGGER_SRC_DIR ${PROJECT_SOURCE_DIR}/../src)

set(EQUINOX_LOGGER_SRC
	${EQUINOX_LOGGER_SRC_DIR}/EquinoxLoggerEngine.cpp
)

set(EQUINOX_LOGGER_TESTS_DIR
	${PROJECT_SOURCE_DIR}/src/
)

set(EQUINOX_LOGGER_TESTS_SRC
	${EQUINOX_LOGGER_TESTS_DIR}/TimestampProducerTests.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/MultipleThreadsTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/AsyncLogQueueTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/AsyncLogQueueEngineTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/ColorFormatterTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/ConsoleLogsProducerTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/EquinoxLoggerTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/EquinoxLoggerEngineTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/EquinoxLoggerEngineImplTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/FileLogsProducerTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/PerformanceBenchmarkTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/ConfigFileProviderTest.cpp
	${EQUINOX_LOGGER_TESTS_DIR}/LoggerConfigTest.cpp
)

set(EQUINOX_LOGGER_MOCKS_INCLUDE_DIR
	${PROJECT_SOURCE_DIR}/mocks
)

include_directories(${EQUINOX_LOGGER_INCLUDE_DIR} ${EQUINOX_LOGGER_MOCKS_INCLUDE_DIR} ${EQUINOX_LOGGER_MOCKS_INCLUDE_DIR})

add_executable(${PROJECT_NAME} ${EQUINOX_LOGGER_SRC} ${EQUINOX_LOGGER_TESTS_SRC})

# Link to the EquinoxLogger target (automatically handles shared/static and Debug/Release)
add_dependencies(${PROJECT_NAME} EquinoxLogger)
target_link_libraries(${PROJECT_NAME} EquinoxLogger EquinoxLoggerFmt)

# Link GTest libraries
target_link_libraries(${PROJECT_NAME} EquinoxTest_gmock EquinoxTest_gtest_main)