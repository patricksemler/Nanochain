cmake_minimum_required(VERSION 3.16)
project(blockchain CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

# Shared sources (everything except the two entry points: main.cpp and tests.cpp)
set(CORE
    src/Block.cpp
    src/Blockchain.cpp
    src/Transaction.cpp
    src/Crypto.cpp
    src/Wallet.cpp
    src/MerkleProof.cpp
    src/Account.cpp
    src/State.cpp
)

# Application
add_executable(blockchain ${CORE} src/main.cpp)
target_include_directories(blockchain PRIVATE src)
target_link_libraries(blockchain PRIVATE OpenSSL::Crypto)

# Test suite
add_executable(run_tests ${CORE} tests/tests.cpp)
target_include_directories(run_tests PRIVATE src tests)
target_link_libraries(run_tests PRIVATE OpenSSL::Crypto)
