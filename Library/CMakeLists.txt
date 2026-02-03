add_library(glm INTERFACE)
add_library(std INTERFACE
    stb/stb_image.h
)
add_library(Tracy STATIC 
tracy-0.13.1/public/TracyClient.cpp
tracy-0.13.1/public/tracy/Tracy.hpp
)
add_library(ToolBox STATIC 
    ToolBox3D/Include/Vector2.h 
    ToolBox3D/Include/Vector3.h
    ToolBox3D/Include/Vector4.h
    ToolBox3D/Include/Matrix2.h
    ToolBox3D/Include/Matrix3.h
    ToolBox3D/Include/Matrix4.h

    ToolBox3D/Inline/Matrix2.inl
    ToolBox3D/Inline/Matrix3.inl
    ToolBox3D/Inline/Matrix4.inl

    ToolBox3D/Source/Vector2.cpp
    ToolBox3D/Source/Vector3.cpp
    ToolBox3D/Source/Vector4.cpp
    ToolBox3D/Source/Matrix2.cpp
    ToolBox3D/Source/Matrix3.cpp
    ToolBox3D/Source/Matrix4.cpp
)
add_library(tinyobjloader STATIC
    tinyobjloader/tiny_obj_loader.h
    tinyobjloader/tiny_obj_loader.cc
)

add_library(GLFW3 STATIC IMPORTED GLOBAL)

set_target_properties(GLFW3 PROPERTIES
    IMPORTED_LOCATION
        "${CMAKE_CURRENT_SOURCE_DIR}/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.lib"
    INTERFACE_INCLUDE_DIRECTORIES
        "${CMAKE_CURRENT_SOURCE_DIR}/glfw-3.4.bin.WIN64/include"
)

add_library(glad STATIC
    glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/glad/include/glad"
        "${CMAKE_CURRENT_SOURCE_DIR}/glad/include/KHR"
)

# GLM
set_target_properties(glm PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES
        ${CMAKE_CURRENT_SOURCE_DIR}/glm
)

# ToolBox
target_include_directories(ToolBox
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/ToolBox3D/Include
)

# STB
target_include_directories(std
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/stb
)
#  Tracy
target_include_directories(Tracy
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/tracy-0.13.1/public
)

target_sources(tinyobjloader PRIVATE 
    tinyobjloader/tiny_obj_loader.h
    tinyobjloader/tiny_obj_loader.cc
    )


target_compile_definitions(Tracy PUBLIC TRACY_ENABLE)