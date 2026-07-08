include(D:/xiangmu/qT/untitled3/build/Desktop_Qt_6_5_3_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake)
include("${CMAKE_CURRENT_LIST_DIR}/untitled3-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_ALL_MODULES_FOUND_VIA_FIND_PACKAGE "ZlibPrivate;EntryPointPrivate;Core;Gui;Widgets;Widgets;Sql")

qt6_deploy_runtime_dependencies(
    EXECUTABLE D:/xiangmu/qT/untitled3/build/Desktop_Qt_6_5_3_MinGW_64_bit-Debug/untitled3.exe
    GENERATE_QT_CONF
)
