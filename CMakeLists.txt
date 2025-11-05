cmake_minimum_required(VERSION 3.10)
project(GomaPurchaseManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(goma_app
    main.cpp
    src/Enterprise.cpp
    src/Employee.cpp
    src/Provider.cpp
    src/RawMaterial.cpp
    src/Order.cpp
    src/ControllerApp.cpp
)

target_include_directories(goma_app PRIVATE ${CMAKE_SOURCE_DIR}/include)
