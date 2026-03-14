cmake_minimum_required(VERSION 3.28.1)
project(Unturned)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Unturned
        main.cpp
        imgui/imgui.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_widgets.cpp
        imgui/imgui_demo.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/imgui_impl_win32.cpp
        imgui/imgui_impl_dx9.cpp
)

target_compile_definitions(Unturned PRIVATE
        ZYDIS_STATIC_BUILD
        ZYCORE_STATIC_BUILD
        JM_XORSTR_DISABLE_AVX_INTRINSICS
)

target_include_directories(Unturned PRIVATE
        imgui
        ${CMAKE_SOURCE_DIR}/includes/headers/zydis/
        ${CMAKE_SOURCE_DIR}/includes/headers/zydis/zycore/include/
)

target_link_libraries(Unturned
        d3d9
        d3dx9
        dwmapi
        psapi
        xinput
        dbghelp
        ${CMAKE_SOURCE_DIR}/includes/library/libZycore.a
        ${CMAKE_SOURCE_DIR}/includes/library/libZydis.a
)

target_compile_options(Unturned PRIVATE -mavx2 -ldbghelp -g)
