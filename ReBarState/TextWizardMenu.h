#if !defined(NV_STRAPS_REBAR_TEXT_WIZARD_MENU_H)
#define NV_STRAPS_REBAR_TEXT_WIZARD_MENU_H

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

struct DeviceInfo;
struct NvStrapsConfig;

enum class MenuCommand
{
    Quit,
    DiscardQuit,
    SaveConfiguration,
    DiscardConfiguration,
    ShowConfiguration,
    DiscardPrompt,
    GlobalEnable,
    GlobalFallbackEnable,
    SkipS3Resume,
    OverrideBarSizeMask,
    EnableSetupVarCRC,
    ClearSetupVarCRC,
    UEFIConfiguration,
    UEFIBARSizePrompt,
    PerGPUConfigClear,
    PerGPUConfig,
    GPUSelectorByPCIID,
    GPUSelectorByPCISubsystem,
    GPUSelectorByPCILocation,
    GPUVRAMSize,
    GPUSelectorClear,
    GPUSelectorExclude,

    DefaultChoice
};

enum class MenuType
{
    Main,
    GPUConfig,
    GPUBARSize,
    PCIBARSize
};

std::tuple<MenuCommand, unsigned> showMenuPrompt
    (
        std::vector<MenuCommand> const &menu,
        std::optional<MenuCommand>     defaultCommand,
        unsigned short		       defaultValue,
        bool			       isGlobalEnable,
        unsigned short		       device,
        std::vector<DeviceInfo> const &devices,
	NvStrapsConfig const	      &config
    );

bool runConfirmationPrompt(MenuCommand menuCommand);

#endif          // !defined(NV_STRAPS_REBAR_TEXT_WIZARD_MENU_H)
