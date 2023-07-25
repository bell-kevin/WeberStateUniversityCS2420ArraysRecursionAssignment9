# Set minimum CMAKE
cmake_minimum_required(VERSION 3.6 FATAL_ERROR)
project( ClosedHashing )

# require C++14
set( CMAKE_CXX_STANDARD 14 )
set( CMAKE_CXX_EXTENSIONS OFF )
set( CMAKE_CXX_STANDARD_REQUIRED ON )

set( APP_EXECUTABLE HashTableTests )

ADD_EXECUTABLE( ${APP_EXECUTABLE} "src/maze.cpp" )
TARGET_LINK_LIBRARIES( ${APP_EXECUTABLE} )

set_property( DIRECTORY PROPERTY VS_STARTUP_PROJECT ${APP_EXECUTABLE} )

include (CTest)
add_test(${APP_EXECUTABLE}_testSolveMaze ${APP_EXECUTABLE} 1)
add_test(${APP_EXECUTABLE}_findMazeVoids ${APP_EXECUTABLE} 2)

find_program(VALGRIND "valgrind")
if(VALGRIND)
	add_custom_target(valgrind
		COMMAND "${VALGRIND}" --tool=memcheck --leak-check=yes --show-reachable=yes $<TARGET_FILE:${APP_EXECUTABLE}>)
endif()
