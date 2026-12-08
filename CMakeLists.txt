cmake_minimum_required(VERSION 4.0)
project(FSTM)

set(CMAKE_CXX_STANDARD 23)
set(OPENSSL_USE_STATIC_LIBS TRUE)

add_subdirectory(src)

find_package(OpenSSL REQUIRED)
target_link_libraries(fstm PRIVATE OpenSSL::Crypto)
target_link_libraries(fstm PRIVATE rapidyaml)
