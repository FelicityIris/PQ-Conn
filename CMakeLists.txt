cmake_minimum_required(VERSION 3.25)

project(PQ-Conn
	VERSION 0.1.0
	DESCRIPTION "Post-Quantum Secure Messaging System"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenSSL 3.5 REQUIRED COMPONENTS Crypto)
find_package(Threads REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

find_path(ASIO_INCLUDE_DIR
	NAMES asio.hpp
	REQUIRED
)

# Common configuration
add_library(pqconn_common INTERFACE)

target_include_directories(pqconn_common INTERFACE
    ${PROJECT_SOURCE_DIR}/include
    ${ASIO_INCLUDE_DIR}
)

target_compile_definitions(pqconn_common INTERFACE
    ASIO_STANDALONE
)

target_link_libraries(pqconn_common INTERFACE
    OpenSSL::Crypto
    Threads::Threads
    nlohmann_json::nlohmann_json
)

# Cryptographic Library
add_library(pqconn_crypto STATIC
	src/crypto/openssl/kem.cxx
)

target_link_libraries(pqconn_crypto PUBLIC
	pqconn_common
)

# Compiler warnings
if(MSVC)
    target_compile_options(pqconn_common INTERFACE
        /W4
        /permissive-
    )
else()
    target_compile_options(pqconn_common INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Client
add_executable(pqconn-client
    src/client/main.cxx
)

target_link_libraries(pqconn-client PRIVATE
    pqconn_common
)

# Server
add_executable(pqconn-server
    src/server/main.cxx
)

target_link_libraries(pqconn-server PRIVATE
    pqconn_common
)

# Testing
include(CTest)

if (BUILD_TESTING)
	find_package(GTest CONFIG REQUIRED)

	add_executable(test_kem
		tests/crypto/test_kem.cxx
	)

	target_link_libraries(test_kem PRIVATE
		pqconn_crypto
		GTest::gtest_main
	)

	include(GoogleTest)
	gtest_discover_tests(test_kem)
endif()
