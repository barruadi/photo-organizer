cmake_minimum_required(VERSION 3.26)
project(Photo_Organizer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(OpenGL REQUIRED)

add_executable(Photo_Organizer
    src/main.cc
    src/glad.c
    
    src/photo-organizer/render/opengl_context.cc
    src/photo-organizer/render/ui_context.cc
    src/photo-organizer/app/application.cc
    src/photo-organizer/window/window.cc
    src/photo-organizer/ui/photo_view.cc
    src/photo-organizer/ui/folder_panel.cc

    ${CMAKE_SOURCE_DIR}/dependencies/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/backends/imgui_impl_glfw.cpp
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/backends/imgui_impl_opengl3.cpp
)


if(APPLE)
    target_compile_definitions(Photo_Organizer PRIVATE GL_SILENCE_DEPRECATION)
endif()


target_include_directories(Photo_Organizer PRIVATE
    ${CMAKE_SOURCE_DIR}/dependencies
    ${CMAKE_SOURCE_DIR}/dependencies/imgui
    ${CMAKE_SOURCE_DIR}/dependencies/ImGuiFileBrowser
    ${CMAKE_SOURCE_DIR}/dependencies/stb
    ${CMAKE_SOURCE_DIR}/dependencies/imgui/backends
    ${CMAKE_SOURCE_DIR}/src/photo-organizer
)


set_target_properties(Photo_Organizer PROPERTIES
    INSTALL_RPATH "@executable_path/../lib"
    BUILD_WITH_INSTALL_RPATH TRUE
)


target_link_libraries(Photo_Organizer PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/libglfw.3.4.dylib
    OpenGL::GL
)


add_custom_command(TARGET Photo_Organizer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:Photo_Organizer>/../lib
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/libglfw.3.4.dylib
        $<TARGET_FILE_DIR:Photo_Organizer>/../lib
)
