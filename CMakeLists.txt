cmake_minimum_required(VERSION 3.16)
project(RaylibTest)

set(CMAKE_CXX_STANDARD 17)

# Путь к raylib
set(RAYLIB_PATH "C:/Riory/Raylib")

# Поиск raylib
find_path(RAYLIB_INCLUDE_DIR raylib.h PATHS "${RAYLIB_PATH}/include")
find_library(RAYLIB_LIBRARY raylib PATHS "${RAYLIB_PATH}/lib")

if(NOT RAYLIB_INCLUDE_DIR OR NOT RAYLIB_LIBRARY)
    message(FATAL_ERROR "Raylib not found! Check path: ${RAYLIB_PATH}")
endif()

# Создаем исполняемый файл
add_executable(${PROJECT_NAME} main.cpp
        Other/LeftMenuButtons.cpp
        Other/LeftMenuButtons.h
        Other/Buttons.cpp
        Other/Buttons.h
        Other/Style.h
        Other/Style.cpp
        Other/MenuManager.cpp
        Other/MenuManager.h
        PathfindingWays/PathfindingWays.cpp
        PathfindingWays/PathfindingWays.h
        BinaryTree/BinaryTree.cpp
        BinaryTree/BinaryTree.h
        LinearLists/LinearLists.cpp
        LinearLists/LinearLists.h
        SortingArrays/SortingArrays.cpp
        SortingArrays/SortingArrays.h
)

# Подключаем заголовки
target_include_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_INCLUDE_DIR})

# Подключаем библиотеки
target_link_libraries(${PROJECT_NAME} ${RAYLIB_LIBRARY})

# Системные библиотеки для Windows
if(WIN32)
    target_link_libraries(${PROJECT_NAME}
            opengl32
            gdi32
            winmm
    )
endif()

message(STATUS "Raylib test project configured successfully!")