cmake_minimum_required(VERSION 3.15)
project(NodeEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt5 COMPONENTS Widgets Core Gui REQUIRED)

set(MODULE_NAME NodeEditor)

file(GLOB_RECURSE SOURCES "view/*.cpp")
file(GLOB_RECURSE HEADERS "view/*.h" "view/*.hpp" "node/QtNodes/*.hpp")
file(GLOB_RECURSE RESOURCES "mynode.qrc")

qt5_add_resources(RESOURCES_RCC ${RESOURCES})

add_library(${MODULE_NAME} SHARED
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES_RCC}
)

set_target_properties(${MODULE_NAME} PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)

# 关键修复：定义 QtNodes 和本项目的导出宏
target_compile_definitions(${MODULE_NAME} PRIVATE
    QTNODES_SHARED          # 假设 QtNodes 是动态库
    NODE_EDITOR_SHARED      # 本项目为动态库
    NODE_EDITOR_EXPORTS     # 关键修复：强制本项目导出符号
)

target_include_directories(${MODULE_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/node
    ${CMAKE_CURRENT_SOURCE_DIR}/node/QtNodes
    ${Qt5Widgets_INCLUDE_DIRS}
)

# 关键修复：使用完整的库路径
target_link_libraries(${MODULE_NAME} PRIVATE
    Qt5::Widgets
    Qt5::Core
    Qt5::Gui
    "${CMAKE_CURRENT_SOURCE_DIR}/node/lib-debug/QtNodes.lib"
)