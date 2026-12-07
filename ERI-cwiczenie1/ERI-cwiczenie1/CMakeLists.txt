# CMakeList.txt : CMake project for ERI-cwiczenie1, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (ERI-cwiczenie1 "main.cpp" "Vector2.cpp" "Vector2.h" "Vector2i.cpp" "Vector2i.h" "AStar.h" "AStar.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ERI-cwiczenie1 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
