cmake_minimum_required(VERSION 3.30)
# set(CMAKE_VERBOSE_MAKEFILE ON)

# The version number here is the canonical one for the project. Run
# bump-version to increment the patch number and propagate the new version to
# version.hpp.

project(rs-core
    VERSION 0.1.243
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS=1)
    add_compile_options(/EHsc /Gy /MP /O2 /sdl /utf-8 /W4 /WX)
else()
    set(THREADS_PREFER_PTHREAD_FLAG TRUE)
    add_compile_options(-finput-charset=UTF-8 -march=native -O2
        -Wall -Wextra -Wpedantic -Werror
        -Wconversion -Wdouble-promotion -Wformat=2 -Wnull-dereference
        -Wold-style-cast -Wshadow -Wundef -Wsign-conversion)
    if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compile_options(-Wcomma -Wextra-semi-stmt -Wheader-hygiene -Wlifetime-safety
            -Wloop-analysis -Wreturn-std-move -Wself-assign-overloaded -Wsuggest-destructor-override
            -Wsuggest-override -Wtautological-compare -Wunreachable-code-aggressive)
    endif()
endif()

if(WIN32)
    add_compile_definitions(NOMINMAX=1 UNICODE=1 _UNICODE=1 WINVER=0xa00 _WIN32_WINNT=0xa00)
else()
    add_compile_definitions(_REENTRANT=1 _XOPEN_SOURCE=700)
    if(APPLE)
        add_compile_definitions(_DARWIN_C_SOURCE=1)
    endif()
endif()

find_package(Threads REQUIRED)
find_package(ZLIB REQUIRED)
include_directories(.)
set(library rs-core)
set(unittest test-rs-core)

add_executable(${unittest}

    test/global-test.cpp
    test/alias-core-test.cpp
    test/alias-maths-functions-test.cpp
    test/alias-point-arithmetic-test.cpp
    test/arithmetic-conversion-test.cpp
    test/arithmetic-division-test.cpp
    test/arithmetic-function-test.cpp
    test/astronomy-test.cpp
    test/bitwise-integer-small-binary-5-test.cpp
    test/bitwise-integer-small-binary-35-test.cpp
    test/bitwise-integer-large-binary-35-test.cpp
    test/bitwise-integer-large-binary-100-test.cpp
    test/bitwise-integer-misc-test.cpp
    test/character-conversion-test.cpp
    test/character-properties-test.cpp
    test/compress-test.cpp
    test/constants-test.cpp
    test/dice-basic-test.cpp
    test/dice-set-test.cpp
    test/dice-state-construction-test.cpp
    test/dice-state-enumeration-test.cpp
    test/dice-state-formatting-test.cpp
    test/dice-state-iteration-test.cpp
    test/dice-state-probability-test.cpp
    test/enum-test.cpp
    test/format-floating-point-test.cpp
    test/format-helper-test.cpp
    test/format-integer-test.cpp
    test/format-parse-floating-point-test.cpp
    test/format-parse-integer-general-test.cpp
    test/format-parse-integer-maybe-test.cpp
    test/format-parse-integer-try-test.cpp
    test/format-roman-test.cpp
    test/hash-test.cpp
    test/interpolate-test.cpp
    test/io-test.cpp
    test/iterator-test.cpp
    test/linear-algebra-vector-test.cpp
    test/linear-algebra-matrix-test.cpp
    test/linear-algebra-quaternion-test.cpp
    test/linear-algebra-transform-test.cpp
    test/log-test.cpp
    test/markup-test.cpp
    test/mp-integer-concepts-test.cpp
    test/mp-integer-signed-arithmetic-test.cpp
    test/mp-integer-signed-comparison-test.cpp
    test/mp-integer-signed-conversion-format-test.cpp
    test/mp-integer-signed-conversion-from-integer-test.cpp
    test/mp-integer-signed-conversion-from-string-test.cpp
    test/mp-integer-signed-conversion-to-floating-test.cpp
    test/mp-integer-signed-conversion-to-string-test.cpp
    test/mp-integer-signed-hash-test.cpp
    test/mp-integer-signed-literals-test.cpp
    test/mp-integer-unsigned-arithmetic-test.cpp
    test/mp-integer-unsigned-comparison-test.cpp
    test/mp-integer-unsigned-conversion-from-string-test.cpp
    test/mp-integer-unsigned-conversion-general-test.cpp
    test/mp-integer-unsigned-conversion-to-string-test.cpp
    test/mp-integer-unsigned-hash-test.cpp
    test/mp-integer-unsigned-literals-test.cpp
    test/random-algorithm-test.cpp
    test/random-choice-test.cpp
    test/random-engine-test.cpp
    test/random-float-test.cpp
    test/random-integer-test.cpp
    test/random-iterator-test.cpp
    test/random-spatial-test.cpp
    test/range-algorithms-test.cpp
    test/range-concepts-test.cpp
    test/range-functions-test.cpp
    test/rational-int-arithmetic-test.cpp
    test/rational-int-comparison-test.cpp
    test/rational-int-construction-test.cpp
    test/rational-int-formatting-test.cpp
    test/rational-int-properties-test.cpp
    test/rational-mp-integer-basics-test.cpp
    test/rational-mp-integer-maths-addition-subtraction-test.cpp
    test/rational-mp-integer-maths-division-test.cpp
    test/rational-mp-integer-maths-multiplication-test.cpp
    test/rational-mp-integer-string-conversion-test.cpp
    test/root-finding-test.cpp
    test/scope-test.cpp
    test/static-string-test.cpp
    test/statistics-test.cpp
    test/terminal-test.cpp
    test/thread-pool-test.cpp
    test/typelist-test.cpp
    test/typename-test.cpp
    test/unit-counted-test.cpp
    test/uuid-test.cpp
    test/version-test.cpp
    test/unit-test.cpp

)

target_link_libraries(${unittest}
    PRIVATE Threads::Threads
    PRIVATE ZLIB::ZLIB
)

install(DIRECTORY ${library} DESTINATION include)
