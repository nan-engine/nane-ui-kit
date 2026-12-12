# The host supplies Dear ImGui (docking), its renderer and its platform backend.
# Compile once per host so the renderer's ImTextureID and imconfig.h always match.
if(NOT TARGET nane::ui_kit)
    add_library(nane::ui_kit INTERFACE IMPORTED GLOBAL)
    set_target_properties(nane::ui_kit PROPERTIES
        INTERFACE_COMPILE_FEATURES cxx_std_20
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/include"
        INTERFACE_SOURCES "${CMAKE_CURRENT_LIST_DIR}/src/ui_kit.cpp")
endif()
