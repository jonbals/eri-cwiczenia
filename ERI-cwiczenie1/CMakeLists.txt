set(SourceFiles 
	"main.cpp" 
	"AStar.cpp" 
	"Vector2i.cpp" 
	"Vector2.cpp"
	"Button.cpp"
)

add_executable(ERI-cwiczenie1 ${SourceFiles})
target_compile_definitions(ERI-cwiczenie1 PRIVATE PROJECT_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(ERI-cwiczenie1 raylib)