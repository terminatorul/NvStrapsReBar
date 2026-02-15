#if !defined(NV_STRAPS_REBAR_TEXT_WIZARD_PAGE_H)
#define NV_STRAPS_REBAR_TEXT_WIZARD_PAGE_H

#include <cstdint>
#include <string>
#include <vector>
#include <iostream>

struct DeviceInfo;
struct NvStrapsConfig;

void showStartupLogo();
void showConfiguration(std::vector<DeviceInfo> const &devices, NvStrapsConfig const &nvStrapsConfig, std::uint_least64_t driverStatus);

inline void showInfo(std::wstring const &message)
{
    std::wcout << message;
}

inline void showError(std::wstring const &message)
{
    std::wcerr << L'\n' << message;
}

inline void showError(std::string const &message)
{
    std::cerr << '\n' << message;
}

inline void showStartupLogo()
{
    std::wcout << L"NvStrapsReBar, based on:\nReBarState (c) 2023 xCuri0\n\n";
}

#endif          // !defined(NV_STRAPS_REBAR_TEXT_WIZARD_PAGE_H)
