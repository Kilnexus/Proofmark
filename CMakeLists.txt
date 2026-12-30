cmake_minimum_required(VERSION 3.16)
project(Proofmark VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Proofmark locates ColumnZero only through its installed CMake package, never
# through a sibling source tree. Set CMAKE_PREFIX_PATH (or ColumnZero_DIR) to an
# installed ColumnZero 0.1.0 prefix.
find_package(ColumnZero 0.1.0 EXACT CONFIG REQUIRED)

add_library(Proofmark STATIC src/diagnostic.c)
add_library(Proofmark::Proofmark ALIAS Proofmark)
target_compile_features(Proofmark PUBLIC c_std_11)
target_include_directories(Proofmark PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_link_libraries(Proofmark PUBLIC ColumnZero::ColumnZero)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(Proofmark PRIVATE
        -Wall -Wextra -Wpedantic -Werror -pedantic-errors)
endif()

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    include(CTest)
    if(BUILD_TESTING)
        add_executable(proofmark_test tests/test_diagnostic.c)
        target_link_libraries(proofmark_test PRIVATE Proofmark::Proofmark)
        if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(proofmark_test PRIVATE
                -Wall -Wextra -Wpedantic -Werror -pedantic-errors)
        endif()
        add_test(NAME proofmark.test COMMAND proofmark_test)
    endif()
endif()

set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/Proofmark")
install(TARGETS Proofmark EXPORT ProofmarkTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
install(FILES include/proofmark/diagnostic.h
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/proofmark")
install(EXPORT ProofmarkTargets NAMESPACE Proofmark:: DESTINATION "${package_dir}")
configure_package_config_file(cmake/ProofmarkConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/ProofmarkConfig.cmake"
    INSTALL_DESTINATION "${package_dir}")
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/ProofmarkConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY ExactVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ProofmarkConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/ProofmarkConfigVersion.cmake"
    DESTINATION "${package_dir}")
