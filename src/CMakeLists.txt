add_library(rapidyaml external/rapidyaml.v0.16.0.singlesrc.cpp)
target_link_options(rapidyaml PRIVATE -static)

add_executable(fstm main.cc diff.cc snapshot.cc init.cc tracker.cc fs.cc timeline.cc commands.cc)
target_link_options(fstm PRIVATE -static)

if(DEFINED DEBUG)
    target_compile_definitions(fstm PRIVATE DEBUG)
endif ()