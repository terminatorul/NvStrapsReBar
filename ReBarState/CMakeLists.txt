cmake_minimum_required(VERSION 3.28)

project("NvStrapsReBar" LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT REBAR_DXE_DIRECTORY)
    cmake_path(SET REBAR_DXE_DIRECTORY NORMALIZE "${CMAKE_CURRENT_SOURCE_DIR}/../ReBarDxe")
endif()

add_executable(NvStrapsReBar
        "${REBAR_DXE_DIRECTORY}/include/LocalAppConfig.h"
        "${REBAR_DXE_DIRECTORY}/include/DeviceRegistry.h"
        "${REBAR_DXE_DIRECTORY}/DeviceRegistry.c"
        "${REBAR_DXE_DIRECTORY}/include/EfiVariable.h"
        "${REBAR_DXE_DIRECTORY}/EfiVariable.c"
        "${REBAR_DXE_DIRECTORY}/include/NvStrapsConfig.h"
        "${REBAR_DXE_DIRECTORY}/NvStrapsConfig.c"
        "${REBAR_DXE_DIRECTORY}/include/StatusVar.h"
        "${REBAR_DXE_DIRECTORY}/StatusVar.c"
        "NvStrapsConfig.cpp"
        "DeviceList.cpp"
        "TextWizardPage.cpp"
        "TextWizardMenu.cpp"
        "ConfigurationWizard.cpp"
        "ReBarState.cc")

set_property(SOURCE
	"${REBAR_DXE_DIRECTORY}/DeviceRegistry.c"
	"${REBAR_DXE_DIRECTORY}/EfiVariable.c"
	"${REBAR_DXE_DIRECTORY}/NvStrapsConfig.c"
	"${REBAR_DXE_DIRECTORY}/StatusVar.c"

	# compile shared C files as C++ but without C++ headers/libraries
	APPEND PROPERTY COMPILE_DEFINITIONS "NVSTRAPS_DXE_DRIVER")

set_property(SOURCE
	"${REBAR_DXE_DIRECTORY}/DeviceRegistry.c"
	"${REBAR_DXE_DIRECTORY}/EfiVariable.c"
	"${REBAR_DXE_DIRECTORY}/NvStrapsConfig.c"
	"${REBAR_DXE_DIRECTORY}/StatusVar.c"
	PROPERTY LANGUAGE CXX)

target_compile_features(NvStrapsReBar PRIVATE c_std_17 cxx_std_17)
target_include_directories(NvStrapsReBar PRIVATE "${REBAR_DXE_DIRECTORY}/include" "${NvStrapsReBar_SOURCE_DIR}")

if(WIN32)
    target_link_libraries(NvStrapsReBar PRIVATE "DXGI" "SetupAPI" "CfgMgr32")

    if(MSVC)
        set_target_properties(NvStrapsReBar PROPERTIES LINK_FLAGS " /MANIFESTUAC:\"level='requireAdministrator' uiAccess='false'\" ")
    endif()
elseif(UNIX)
    target_link_libraries(NvStrapsReBar PRIVATE "pci")
endif()

if(ENABLE_TESTING)
    enable_testing()
    add_subdirectory(test)
endif()
