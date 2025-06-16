
project(
	inplace-vector
	VERSION 0.1
	DESCRIPTION "Inplace Vector"
	HOMEPAGE_URL "https://github.com/iferrer20/inplace-vector-cpp"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(${PROJECT_NAME} INTERFACE)

target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

