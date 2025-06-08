project(NodeEditor)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt5 COMPONENTS Widgets Core Gui REQUIRED)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 收集源文件
set(DIRS view)
foreach(DIR ${DIRS})
    file(GLOB_RECURSE DIR_SOURCES "${DIR}/*.cpp" "${DIR}/*.h" "${DIR}/*.hpp")
    list(APPEND NODEEDITOR_SOURCES ${DIR_SOURCES})
#    file(GLOB_RECURSE DIR_LIBS "${DIR}/*.lib")
#    list(APPEND NODEEDITOR_LIBS ${DIR_LIBS})
#    file(GLOB_RECURSE DIR_DLLS "${DIR}/*.dll")
#    list(APPEND NODEEDITOR_DLLS ${DIR_DLLS})
endforeach()
set(DIRS viewmodel)
foreach(DIR ${DIRS})
    file(GLOB_RECURSE DIR_SOURCES "${DIR}/*.cpp" "${DIR}/*.h" "${DIR}/*.hpp")
    list(APPEND NODEEDITOR_SOURCES ${DIR_SOURCES})
#    file(GLOB_RECURSE DIR_LIBS "${DIR}/*.lib")
#    list(APPEND NODEEDITOR_LIBS ${DIR_LIBS})
#    file(GLOB_RECURSE DIR_DLLS "${DIR}/*.dll")
#    list(APPEND NODEEDITOR_DLLS ${DIR_DLLS})
endforeach()
set(DIRS model)
foreach(DIR ${DIRS})
    file(GLOB_RECURSE DIR_SOURCES "${DIR}/*.cpp" "${DIR}/*.h" "${DIR}/*.hpp")
    list(APPEND NODEEDITOR_SOURCES ${DIR_SOURCES})
#    file(GLOB_RECURSE DIR_LIBS "${DIR}/*.lib")
#    list(APPEND NODEEDITOR_LIBS ${DIR_LIBS})
#    file(GLOB_RECURSE DIR_DLLS "${DIR}/*.dll")
#    list(APPEND NODEEDITOR_DLLS ${DIR_DLLS})
endforeach()
set(DIRS mvvm)
foreach(DIR ${DIRS})
    file(GLOB_RECURSE DIR_SOURCES "${DIR}/*.cpp" "${DIR}/*.h" "${DIR}/*.hpp")
    list(APPEND NODEEDITOR_SOURCES ${DIR_SOURCES})
#    file(GLOB_RECURSE DIR_LIBS "${DIR}/*.lib")
#    list(APPEND NODEEDITOR_LIBS ${DIR_LIBS})
#    file(GLOB_RECURSE DIR_DLLS "${DIR}/*.dll")
#    list(APPEND NODEEDITOR_DLLS ${DIR_DLLS})
endforeach()

# 收集库文件
set(LIB_DIRS lib-debug)
foreach(DIR ${LIB_DIRS})
    file(GLOB_RECURSE DIR_LIBS "${DIR}/*.lib")
    list(APPEND NODEEDITOR_LIBS ${DIR_LIBS})
    file(GLOB_RECURSE DIR_DLLS "${DIR}/*.dll")
    list(APPEND NODEEDITOR_DLLS ${DIR_DLLS})
endforeach()

# 收集资源文件
file(GLOB NODEEDITOR_RESOURCES "view/resource/*.qrc")

# 打印 NODEEDITOR_LIBS 和 NODEEDITOR_DLLS
message("NODEEDITOR_LIBS: ${NODEEDITOR_LIBS}")
message("NODEEDITOR_DLLS: ${NODEEDITOR_DLLS}")

# 创建库
add_library(NodeEditor SHARED
        ${NODEEDITOR_SOURCES}
        ${NODEEDITOR_RESOURCES}
)

# 定义 QtNodes 和本项目的导出宏
target_compile_definitions(NodeEditor PUBLIC
        QTNODES_SHARED
        NODE_EDITOR_SHARED
#        NODE_EDITOR_EXPORTS
)

# 添加这行，强制导出所有符号
set_target_properties(NodeEditor PROPERTIES
        WINDOWS_EXPORT_ALL_SYMBOLS ON
)

# 添加 QtNodes 库目录
set(QTNODES_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/QtNodes)

# 设置包含目录
target_include_directories(NodeEditor
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接 Qt 库
target_link_libraries(NodeEditor PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Gui
        ${NODEEDITOR_LIBS}
        ${QTNODES_LIB_DIR}/lib-$<LOWER_CASE:$<CONFIG>>/QtNodes.lib
)

# 复制 DLL 到输出目录
if(MSVC)
    add_custom_command(TARGET NodeEditor POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${QTNODES_LIB_DIR}/lib-$<LOWER_CASE:$<CONFIG>>/QtNodes.dll"
            "$<TARGET_FILE_DIR:NodeEditor>"
    )
    foreach(DLL_FILE ${NODEEDITOR_DLLS})
        add_custom_command(TARGET NodeEditor POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DLL_FILE}"
                "$<TARGET_FILE_DIR:NodeEditor>"
        )
    endforeach()
endif()
