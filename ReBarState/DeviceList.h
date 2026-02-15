#if !defined(NV_STRAPS_REBAR_DEVICE_LIST_H)
#define NV_STRAPS_REBAR_DEVICE_LIST_H

#include <cstdint>
#include <string>
#include <vector>

struct DeviceInfo
{
    std::uint_least16_t vendorID, deviceID, subsystemVendorID, subsystemDeviceID;
    std::uint_least8_t  bus, device, function;

    bool           busLocationSelector;

    struct
    {
	std::uint_least16_t vendorID, deviceID;
	std::uint_least8_t  bus, dev, func;
    }
		   bridge;

    struct
    {
	std::uint_least64_t Base, Top;
    }
		   bar0;
    std::uint_least64_t currentBARSize;
    std::uint_least64_t dedicatedVideoMemory;
    std::wstring        productName;
};

std::wstring formatMemorySize(std::uint_least64_t size);
std::vector<DeviceInfo> const &getDeviceList();

#endif          // !defined(NV_STRAPS_REBAR_DEVICE_LIST_H)
