from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout
from conan.tools.files import copy

class DarkMetalConanFile(ConanFile):
    name = "darkmetal-engine"
    version = "1.0.0"
    url = "https://github.com/Subject9x/darkmetal-engine"
    license = "GPL-2.0-only"
    build_requires = "cmake/4.5.1"
    test_requires = "catch2/3.8.1"
    requires = "sdl/2.32.10", "vorbis/1.3.7", "zlib/1.4", "freetype/2.15.0", "theora/1.1.1"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"
    default_options = {
      "*:shared": False,
    }

    def requirements(self):
        if self.settings.os == "Linux":
            self.requires("libpng/1.6.59")
            self.requires("libjpeg-turbo/3.2.1")

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure(cli_args=["-DCMAKE_POLICY_VERSION_MINIMUM=3.5"])
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.configure(cli_args=["-DCMAKE_POLICY_VERSION_MINIMUM=3.5"])
        cmake.install()
