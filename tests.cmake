find_package(Catch2 QUIET)

if (NOT Catch2_FOUND)
    return()
endif()

file(GLOB_RECURSE TEST_SRC_FILES CONFIGURE_DEPENDS src/*.test.cpp)
file(GLOB TESTABLE_SRC_FILES CONFIGURE_DEPENDS src/*.cpp src/**/*.cpp)

add_executable(${PROJECT_NAME}-tests ${TESTABLE_SRC_FILES} ${TEST_SRC_FILES})

set_target_properties(${PROJECT_NAME}-tests PROPERTIES CXX_STANDARD 23 CXX_SCAN_FOR_MODULES ON)
target_include_directories(${PROJECT_NAME}-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME}-tests PRIVATE Catch2::Catch2WithMain)

if (MSVC)
	target_compile_options(${PROJECT_NAME}-tests PRIVATE /bigobj)
endif()

file(GLOB TEST_PNG_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/images/*.png ${CMAKE_CURRENT_SOURCE_DIR}/src/images/*.jpg)

add_custom_command(
      TARGET ${PROJECT_NAME}-tests PRE_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}-tests>/images
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${TEST_PNG_FILES}
          $<TARGET_FILE_DIR:${PROJECT_NAME}-tests>/images/
      COMMENT "Copying test images"
  )

include(CTest)
include(Catch)
catch_discover_tests(${PROJECT_NAME}-tests)

add_custom_target(run-${PROJECT_NAME}-tests ALL
    COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION> --output-on-failure
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS ${PROJECT_NAME}-tests
    COMMENT "Running ${PROJECT_NAME}-tests"
)