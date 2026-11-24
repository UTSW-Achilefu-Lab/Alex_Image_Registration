cmake_minimum_required(VERSION 3.6)


set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}" ${CMAKE_MODULE_PATH})
set (CMAKE_CXX_STANDARD 17)


project(IrVisTrafoTest)
find_package(PkgConfig REQUIRED)

find_package(OpenCV REQUIRED)
if (OpenCV_FOUND)
	message("Found OpenCV")
	message("Includes:" %{OpenCV_INCLUDE_DIRS})
endif(OpenCV_FOUND)

add_executable( IrVisTrafoTest IrVisTrafoTest.cpp )

target_link_libraries(IrVisTrafoTest ${OpenCV_LIBS})

