find_package(Catch2 QUIET)

if (NOT Catch2_FOUND)
    return()
endif()

if (WIN32)
set(TEST_SRC_FILES src/image_jpeg.test.cpp 
                   src/image_wic.win32.cpp
                   src/image_png.test.cpp 
                   src/image_zone.test.cpp 
                   src/image_jpeg.win32.cpp
                   src/image_png.win32.cpp)
else()
set(TEST_SRC_FILES 
    src/image_jpeg.test.cpp 
    src/image_png.test.cpp 
    src/image_zone.test.cpp
    src/image_jpeg.c
src/image_png.c)
endif()

add_executable(${PROJECT_NAME}-tests ${TEST_SRC_FILES})

set_target_properties(${PROJECT_NAME}-tests PROPERTIES CXX_STANDARD 23 C_STANDARD 17)

# make doesn't yet module scanning
# and gcc doesn't support import std, so windows only for now
if (WIN32)
set_target_properties(${PROJECT_NAME}-tests PROPERTIES CXX_SCAN_FOR_MODULES ON)
endif()

target_include_directories(${PROJECT_NAME}-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME}-tests PRIVATE Catch2::Catch2WithMain)

if (NOT WIN32)
    target_link_libraries(${PROJECT_NAME}-tests PRIVATE PNG::PNG libjpeg-turbo::libjpeg-turbo)
endif()


if (MSVC)
	target_compile_options(${PROJECT_NAME}-tests PRIVATE /bigobj)
endif()

file(GLOB TEST_IMG_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/images/*.png ${CMAKE_CURRENT_SOURCE_DIR}/src/images/*.jpg)

add_custom_command(
      TARGET ${PROJECT_NAME}-tests PRE_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}-tests>/images
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${TEST_IMG_FILES}
          $<TARGET_FILE_DIR:${PROJECT_NAME}-tests>/images/
      COMMENT "Copying test images"
  )

include(CTest)
include(Catch)
catch_discover_tests(${PROJECT_NAME}-tests WORKING_DIRECTORY $<TARGET_FILE_DIR:${PROJECT_NAME}-tests>)

add_custom_target(run-${PROJECT_NAME}-tests ALL
    COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION> --output-on-failure
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS ${PROJECT_NAME}-tests
    COMMENT "Running ${PROJECT_NAME}-tests"
)
