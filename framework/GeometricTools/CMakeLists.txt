project(GeometricTools)
add_library(${PROJECT_NAME} INTERFACE)
add_library(Framework::GeometricTools ALIAS GeometricTools)
target_include_directories(GeometricTools INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})