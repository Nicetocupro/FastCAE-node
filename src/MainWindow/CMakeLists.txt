#-----------------------------------------------------------------------------
# 头文件搜索路径
#-----------------------------------------------------------------------------
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/..)

set(CMAKE_CXX_STANDARD 17)

#-----------------------------------------------------------------------------
# 自动添加 include 目录
#-----------------------------------------------------------------------------
set(CMAKE_INCLUDE_CURRENT_DIR ON)

#-----------------------------------------------------------------------------
# 添加资源文件
#-----------------------------------------------------------------------------
set(_qrc "${CMAKE_CURRENT_SOURCE_DIR}/../qrc/qianfan.qrc" "${CMAKE_CURRENT_SOURCE_DIR}/../qrc/License.qrc")
set(_lang "${CMAKE_CURRENT_SOURCE_DIR}/../qrc/translations.qrc")
qt5_add_resources(_resource ${_qrc} ${_lang})

#-----------------------------------------------------------------------------
# 源码扫描
#-----------------------------------------------------------------------------
file(GLOB _ui "*.ui")
file(GLOB _header "*.h")
file(GLOB _source "*.cpp")
qt5_wrap_ui(_interface ${_ui})

#-----------------------------------------------------------------------------
# 添加动态库目标
#-----------------------------------------------------------------------------
add_library(MainWindow SHARED
    ${_resource}
    ${_interface}
    ${_header}
    ${_source}
)

#-----------------------------------------------------------------------------
# 定义导出宏
#-----------------------------------------------------------------------------
target_compile_definitions(MainWindow PRIVATE
    "MAINWINDOW_EXPORTS"
)

#-----------------------------------------------------------------------------
# 添加接口声明宏
#-----------------------------------------------------------------------------
target_compile_definitions(MainWindow PRIVATE "MAINWINDOW_API")

#-----------------------------------------------------------------------------
# 依赖库列表（关键修复：添加 NodeEditor 到依赖列表）
#-----------------------------------------------------------------------------
list(APPEND _depend_library 
    Common 
    PythonModule 
    SARibbonBar 
    Settings 
    DataProperty 
    MeshData 
    Material 
    Geometry 
    ConfigOptions 
    SelfDefObject 
    ModelData 
    ModuleBase 
    PluginManager 
    GmshModule 
    PostInterface 
    PostRenderData 
    PostWidgets 
    ProjectTree 
    GeometryCommand 
    GeometryWidgets 
    IO 
    SolverControl 
    MainWidgets 
    UserGuidence 
    Common 
    NodeEditor  # 确保 NodeEditor 在依赖列表中
)

if(_WIN_)
    list(APPEND _depend_library XGenerateReport)
endif()

list(APPEND _runtimes_libraries
    Qt5::Core 
    Qt5::Gui 
    Qt5::Widgets 
    VTK::CommonColor 
    VTK::CommonComputationalGeometry 
    VTK::CommonCore 
    VTK::CommonDataModel 
    VTK::CommonExecutionModel 
    VTK::CommonMath 
    VTK::CommonMisc 
    VTK::CommonSystem 
    VTK::CommonTransforms 
    VTK::FiltersCore 
    VTK::FiltersExtraction 
    VTK::FiltersGeneral 
    VTK::FiltersGeometry 
    VTK::FiltersSources 
    VTK::FiltersStatistics 
    VTK::IOCore 
    VTK::IOLegacy 
    VTK::IOXML 
    VTK::IOXMLParser 
    VTK::ImagingCore 
    VTK::ImagingFourier 
    VTK::ImagingMath 
    VTK::InteractionStyle 
    VTK::ParallelCore 
    VTK::ParallelDIY 
    VTK::RenderingCore 
    VTK::RenderingFreeType 
    VTK::RenderingOpenGL2 
    VTK::RenderingUI 
    VTK::RenderingVolume 
    VTK::RenderingVolumeOpenGL2 
    VTK::doubleconversion 
    VTK::expat 
    VTK::freetype 
    VTK::glew 
    VTK::lz4 
    VTK::lzma 
    VTK::sys 
    VTK::zlib
)

target_include_directories(MainWindow PRIVATE 
    ${Qwt_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../node-editor/QtNodes
)

#-----------------------------------------------------------------------------
# 链接依赖库
#-----------------------------------------------------------------------------
target_link_libraries(MainWindow PRIVATE
    ${_runtimes_libraries}
    ${_depend_library}
    ${CMAKE_CURRENT_SOURCE_DIR}/../../node-editor/QtNodes/lib-debug/QtNodes.lib
)

#-----------------------------------------------------------------------------
# 添加依赖关系
#-----------------------------------------------------------------------------
add_dependencies(MainWindow ${_depend_library})

#-----------------------------------------------------------------------------
# 添加运行时依赖关系
#-----------------------------------------------------------------------------
set(FastCAE_MainWindow_Runtimes_Libraries ${_runtimes_libraries} PARENT_SCOPE)

# 启用 MOC
set_target_properties(MainWindow PROPERTIES
    AUTOMOC ON
    MOC_HONOR_MACROS ON
)