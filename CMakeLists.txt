# CMakeList.txt : fichier projet CMake de niveau supérieur, effectuez une configuration globale
# et incluez les sous-projets ici.
#
cmake_minimum_required (VERSION 3.8)
project (Main)

# Activez Rechargement à chaud pour les compilateurs MSVC si cela est pris en charge.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()


find_package( OpenGL REQUIRED )

add_executable (Main "ModernOpenGL/ModernOpenGL.cpp" "ModernOpenGL/pch.h")

# Incluez les sous-projets.
add_subdirectory ("Engine/Core")
add_subdirectory ("Engine/OpenGL")
add_subdirectory ("Library")
target_compile_features(Main PRIVATE cxx_std_17)

target_link_libraries(Main PRIVATE Core OpenGL_Backend glad GLFW3 glm std ToolBox Tracy tinyobjloader)
set_target_properties(Main PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Main>"
)

## find all the shader files under the shaders folder
file(GLOB_RECURSE GLSL_SOURCE_FILES
    "${PROJECT_SOURCE_DIR}/Assets/shaders/*.frag"
    "${PROJECT_SOURCE_DIR}/Assets/shaders/*.vert"
    "${PROJECT_SOURCE_DIR}/Assets/shaders/*.comp"
    )

## iterate each shader
foreach(GLSL ${GLSL_SOURCE_FILES})
  message(STATUS "BUILDING SHADER")
  get_filename_component(FILE_NAME ${GLSL} NAME)
  set(SPIRV "${PROJECT_SOURCE_DIR}/Assets/Shaders/${FILE_NAME}.spv")
  message(STATUS ${GLSL})
  ##execute glslang command to compile that specific shader
  add_custom_command(
    OUTPUT ${SPIRV}
    COMMAND ${GLSL_VALIDATOR} -V ${GLSL} -o ${SPIRV}
    DEPENDS ${GLSL})
  list(APPEND SPIRV_BINARY_FILES ${SPIRV})
endforeach(GLSL)

# --- Collect assets (.png,.jpg, .obj, .mtl)
file(GLOB _ASSETS_FILES
    "${PROJECT_SOURCE_DIR}/Assets/Obj/*.png"
    "${PROJECT_SOURCE_DIR}/Assets/Obj/*.jpg"
    "${PROJECT_SOURCE_DIR}/Assets/Obj/*.mtl"
    "${PROJECT_SOURCE_DIR}/Assets/Obj/*.obj"
)

# --- Copy everything in ONE post-build step
add_custom_command(TARGET Main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:Main>/Assets

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:Main>/Assets"

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PROJECT_SOURCE_DIR}/Library/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.dll"
        "$<TARGET_FILE_DIR:Main>"
)

