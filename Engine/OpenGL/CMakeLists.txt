add_library(OpenGL_Backend 
    Private/application.cpp
    Private/buffer.cpp
    Private/camera.cpp
    Private/Debug.cpp
    Private/Light.cpp
    Private/material.cpp
    Private/Mesh.cpp
    Private/model.cpp
    Private/scene.cpp
    Private/sceneNode.cpp
    Private/shader.cpp
    Private/Textures.cpp
    Private/transform.cpp
    Private/Exceptions/CompileShaderFailException.cpp
    Private/Exceptions/GladInitializeFailException.cpp
    Private/Exceptions/NoProjectionMatrixException.cpp
    Private/Exceptions/NoShaderFoundException.cpp
    Private/Exceptions/WindowCreationFailException.cpp

    Public/application.h
    Public/buffer.h
    Public/camera.h
    Public/CommonInclude.h
    Public/Debug.h
    Public/ExterneLibrary.h
    Public/Interface.h
    Public/Light.h
    Public/material.h
    Public/Mesh.h
    Public/model.h
    "Public/ResourceManager.h"
    Public/scene.h
    Public/sceneNode.h
    Public/shader.h
    Public/Textures.h
    Public/transform.h
    Public/Exceptions/CompileShaderFailException.h
    Public/Exceptions/GladInitializeFailException.h
    Public/Exceptions/NoProjectionMatrixException.h
    Public/Exceptions/NoShaderFoundException.h
    Public/Exceptions/WindowCreationFailException.h
 "Public/Color.h" "Private/Color.cpp" "Private/ResourceManager.cpp")

target_include_directories(OpenGL_Backend
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Public"
        "${CMAKE_CURRENT_SOURCE_DIR}/Public/Exceptions"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Private"
        "${CMAKE_CURRENT_SOURCE_DIR}/Private/Exceptions"
)

set_target_properties(OpenGL_Backend PROPERTIES
    CXX_STANDARD 17
)

target_link_libraries(OpenGL_Backend
    PRIVATE
        glad
        GLFW3
        glm
        std
        ToolBox
        Core
        Tracy
        tinyobjloader
)
target_compile_definitions(OpenGL_Backend PRIVATE TRACY_ENABLE)