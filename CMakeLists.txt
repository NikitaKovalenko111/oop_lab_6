cmake_minimum_required(VERSION 4.1)
project(oop_lab_6)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED
)

add_library(editor_core SHARED
        core/Point/Point.cpp
        core/Point/Point.h
        core/Shape/Shape.cpp
        core/Shape/Shape.h
        core/SizeObject/SizeObject.cpp
        core/SizeObject/SizeObject.h
        core/PrimitiveShape/PrimitiveShape.cpp
        core/PrimitiveShape/PrimitiveShape.h
        core/Command/Command.h
        core/Export.h
        core/interfaces/ShapePlugin.h
        plugins/commands/DeltaSizeCommand/DeltaSizeCommand.cpp
        plugins/commands/DeltaSizeCommand/DeltaSizeCommand.h
)

target_compile_definitions(editor_core PRIVATE
        EDITOR_CORE_BUILD
)

target_link_libraries(editor_core PUBLIC
        Qt::Core
        Qt::Gui
)

target_include_directories(editor_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(oop_lab_6
        main.cpp

        classes/Storage/Storage.cpp
        classes/Storage/Storage.h

        windows/MainWindow/mainwindow.cpp
        windows/MainWindow/mainwindow.h

        components/PainterWidget/PainterWidget.cpp
        components/PainterWidget/PainterWidget.h

        classes/Group/Group.cpp
        classes/Group/Group.h

        classes/ShapeFactory/ShapeFactory.h

        classes/EditorShapeFactory/EditorShapeFactory.cpp
        classes/EditorShapeFactory/EditorShapeFactory.h

        classes/CommandManager/CommandManager.cpp
        classes/CommandManager/CommandManager.h

        classes/PluginManager/PluginManager.cpp
        classes/PluginManager/PluginManager.h

        plugins/commands/AddCommand/AddCommand.cpp
        plugins/commands/AddCommand/AddCommand.h

        plugins/commands/DeleteCommand/DeleteCommand.cpp
        plugins/commands/DeleteCommand/DeleteCommand.h

        plugins/commands/MoveCommand/MoveCommand.cpp
        plugins/commands/MoveCommand/MoveCommand.h

        plugins/commands/ChangeColorCommand/ChangeColorCommand.cpp
        plugins/commands/ChangeColorCommand/ChangeColorCommand.h

        plugins/commands/ChangeSizeCommand/ChangeSizeCommand.cpp
        plugins/commands/ChangeSizeCommand/ChangeSizeCommand.h

        plugins/commands/GroupCommand/GroupCommand.cpp
        plugins/commands/GroupCommand/GroupCommand.h

        plugins/commands/UngroupCommand/UngroupCommand.cpp
        plugins/commands/UngroupCommand/UngroupCommand.h
)

qt_add_ui(oop_lab_6
        SOURCES
        windows/MainWindow/mainwindow.ui
)

target_link_libraries(oop_lab_6 PRIVATE
        editor_core
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

function(add_shape_plugin target directory shape plugin)
    add_library(${target} MODULE
            ${directory}/${shape}.cpp
            ${directory}/${shape}.h
            ${directory}/${plugin}.cpp
            ${directory}/${plugin}.h
    )

    target_link_libraries(${target} PRIVATE
            editor_core
    )

    set_target_properties(${target} PROPERTIES
            PREFIX ""
            OUTPUT_NAME "${plugin}"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/editor_plugins"
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/editor_plugins"
    )

    add_dependencies(oop_lab_6 ${target})
endfunction()

add_shape_plugin(
        circle_plugin
        plugins/shapes/CCircle
        CCircle
        CirclePlugin
)

add_shape_plugin(
        ellipse_plugin
        plugins/shapes/Ellipse
        Ellipse
        EllipsePlugin
)

add_shape_plugin(
        line_plugin
        plugins/shapes/Line
        Line
        LinePlugin
)

add_shape_plugin(
        rectangle_plugin
        plugins/shapes/Rectangle
        Rectangle
        RectanglePlugin
)

add_shape_plugin(
        square_plugin
        plugins/shapes/Square
        Square
        SquarePlugin
)

add_shape_plugin(
        triangle_plugin
        plugins/shapes/Triangle
        Triangle
        TrianglePlugin
)

if (WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(DEBUG_SUFFIX)

    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()

    get_filename_component(
            QT_INSTALL_PATH
            "${Qt6_DIR}/../../.."
            ABSOLUTE
    )

    if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
        )

        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
        )
    endif ()

    foreach (QT_LIB Core Gui Widgets)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "$<TARGET_FILE:Qt6::${QT_LIB}>"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        )
    endforeach ()
endif ()