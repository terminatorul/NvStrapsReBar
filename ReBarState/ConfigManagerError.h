#if !defined(NV_STRAPS_REBAR_CONFIG_MANAGER_ERROR_H)
#define NV_STRAPS_REBAR_CONFIG_MANAGER_ERROR_H

#include <string>
#include <system_error>

#if defined(WINDOWS) || defined(_WINDOWS) || defined(_WIN64) || defined(_WIN32)
# include <cfgmgr32.h>
#else
enum
{
    CR_SUCCESS                  = 0x00000000ul,
    CR_DEFAULT                  = 0x00000001ul,
    CR_OUT_OF_MEMORY            = 0x00000002ul,
    CR_INVALID_POINTER          = 0x00000003ul,
    CR_INVALID_FLAG             = 0x00000004ul,
    CR_INVALID_DEVNODE          = 0x00000005ul,
    CR_INVALID_DEVINST          = 0x00000005ul,
    CR_INVALID_RES_DES          = 0x00000006ul,
    CR_INVALID_LOG_CONF         = 0x00000007ul,
    CR_INVALID_ARBITRATOR       = 0x00000008ul,
    CR_INVALID_NODELIST         = 0x00000009ul,
    CR_DEVNODE_HAS_REQS         = 0x0000000Aul,
    CR_INVALID_RESOURCEID       = 0x0000000Bul,
    CR_DLVXD_NOT_FOUND          = 0x0000000Cul,
    CR_NO_SUCH_DEVNODE          = 0x0000000Dul,
    CR_NO_SUCH_DEVINST          = 0x0000000Dul,
    CR_NO_MORE_LOG_CONF         = 0x0000000Eul,
    CR_NO_MORE_RES_DES          = 0x0000000Ful,
    CR_ALREADY_SUCH_DEVNODE     = 0x00000010ul,
    CR_ALREADY_SUCH_DEVINST     = 0x00000010ul,
    CR_INVALID_RANGE_LIST       = 0x00000011ul,
    CR_INVALID_RANGE            = 0x00000012ul,
    CR_FAILURE                  = 0x00000013ul,
    CR_NO_SUCH_LOGICAL_DEV      = 0x00000014ul,
    CR_CREATE_BLOCKED           = 0x00000015ul,
    CR_NOT_SYSTEM_VM            = 0x00000016ul,
    CR_REMOVE_VETOED            = 0x00000017ul,
    CR_APM_VETOED               = 0x00000018ul,
    CR_INVALID_LOAD_TYPE        = 0x00000019ul,
    CR_BUFFER_SMALL             = 0x0000001Aul,
    CR_NO_ARBITRATOR            = 0x0000001Bul,
    CR_NO_REGISTRY_HANDLE       = 0x0000001Cul,
    CR_REGISTRY_ERROR           = 0x0000001Dul,
    CR_INVALID_DEVICE_ID        = 0x0000001Eul,
    CR_INVALID_DATA             = 0x0000001Ful,
    CR_INVALID_API              = 0x00000020ul,
    CR_DEVLOADER_NOT_READY      = 0x00000021ul,
    CR_NEED_RESTART             = 0x00000022ul,
    CR_NO_MORE_HW_PROFILES      = 0x00000023ul,
    CR_DEVICE_NOT_THERE         = 0x00000024ul,
    CR_NO_SUCH_VALUE            = 0x00000025ul,
    CR_WRONG_TYPE               = 0x00000026ul,
    CR_INVALID_PRIORITY         = 0x00000027ul,
    CR_NOT_DISABLEABLE          = 0x00000028ul,
    CR_FREE_RESOURCES           = 0x00000029ul,
    CR_QUERY_VETOED             = 0x0000002Aul,
    CR_CANT_SHARE_IRQ           = 0x0000002Bul,
    CR_NO_DEPENDENT             = 0x0000002Cul,
    CR_SAME_RESOURCES           = 0x0000002Dul,
    CR_NO_SUCH_REGISTRY_KEY     = 0x0000002Eul,
    CR_INVALID_MACHINENAME      = 0x0000002Ful,
    CR_REMOTE_COMM_FAILURE      = 0x00000030ul,
    CR_MACHINE_UNAVAILABLE      = 0x00000031ul,
    CR_NO_CM_SERVICES           = 0x00000032ul,
    CR_ACCESS_DENIED            = 0x00000033ul,
    CR_CALL_NOT_IMPLEMENTED     = 0x00000034ul,
    CR_INVALID_PROPERTY         = 0x00000035ul,
    CR_DEVICE_INTERFACE_ACTIVE  = 0x00000036ul,
    CR_NO_SUCH_DEVICE_INTERFACE = 0x00000037ul,
    CR_INVALID_REFERENCE_STRING = 0x00000038ul,
    CR_INVALID_CONFLICT_LIST    = 0x00000039ul,
    CR_INVALID_INDEX            = 0x0000003Aul,
    CR_INVALID_STRUCTURE_SIZE   = 0x0000003Bul
};
#endif

class ConfigManagerErrorCategory: public std::error_category
{
public:
    char const *name() const noexcept override;
    std::string message(int error) const override;

protected:
    ConfigManagerErrorCategory() = default;

    friend std::error_category const &config_manager_error_category();
};

inline std::error_category const &config_manager_error_category()
{
    static ConfigManagerErrorCategory errorCategory;

    return errorCategory;
}

inline std::system_error make_config_ret(int error)
{
    return { error, config_manager_error_category() };
}

inline std::system_error make_config_ret(int error, char const *message)
{
    return { error, config_manager_error_category(), message };
}

inline std::system_error make_config_ret(int error, std::string const &message)
{
    return { error, config_manager_error_category(), message };
}

inline int validate_config_ret(int error)
{
    if (error && !std::uncaught_exceptions())
        throw make_config_ret(error);

    return error;
}

inline int validate_config_ret(int error, char const *message)
{
    if (error && !std::uncaught_exceptions())
        throw make_config_ret(error, message);

    return error;
}

template <int ...SUCCESS_VALUE>
    inline int validate_config_ret(int error)
{
    if (error && !(false || ... || (error == SUCCESS_VALUE)) && !std::uncaught_exceptions())
        throw make_config_ret(error);

    return error;
}

template <int ...SUCCESS_VALUES>
    inline int validate_config_ret(int error, char const *message)
{
    if (error && !(false || ... || (error == SUCCESS_VALUES)) && !std::uncaught_exceptions())
        throw make_config_ret(error, message);

    return error;
}

template <int ...SUCCESS_VALUES>
    inline int validate_config_ret(int error, std::string const &message)
{
    if (error && !(false || ... || (error == SUCCESS_VALUES)) && !std::uncaught_exceptions())
        throw make_config_ret(error, message);

    return error;
}

inline char const *configurationManagerErrorMessage(int error)
{
    switch (error)
    {
    case CR_SUCCESS:                  return "Success";
    case CR_DEFAULT:                  return "Default";
    case CR_OUT_OF_MEMORY:            return "Out of memory";
    case CR_INVALID_POINTER:          return "Invalid pointer";
    case CR_INVALID_FLAG:             return "Invalid flag";
    case CR_INVALID_DEVNODE:          return "Invalid device";
    case CR_INVALID_RES_DES:          return "Invalid resource descriptor";
    case CR_INVALID_LOG_CONF:         return "Invalid logical configuration";
    case CR_INVALID_ARBITRATOR:       return "Invalid arbitrator";
    case CR_INVALID_NODELIST:         return "Invalid node list";
    case CR_DEVNODE_HAS_REQS:         return "Device has reqs";
    case CR_INVALID_RESOURCEID:       return "Invalid resource ID";
    case CR_DLVXD_NOT_FOUND:          return "DLVXD not found";
    case CR_NO_SUCH_DEVNODE:          return "No such device";
    case CR_NO_MORE_LOG_CONF:         return "No more logical configurations";
    case CR_NO_MORE_RES_DES:          return "No more resource descriptors";
    case CR_ALREADY_SUCH_DEVNODE:     return "Device already exists";
    case CR_INVALID_RANGE_LIST:       return "Invalid range list";
    case CR_INVALID_RANGE:            return "Invalid range";
    case CR_FAILURE:                  return "Failure";
    case CR_NO_SUCH_LOGICAL_DEV:      return "No such logical device";
    case CR_CREATE_BLOCKED:           return "Create blocked";
    case CR_NOT_SYSTEM_VM:            return "Not system VM";
    case CR_REMOVE_VETOED:            return "Remove vetoed";
    case CR_APM_VETOED:               return "APM vetoed";
    case CR_INVALID_LOAD_TYPE:        return "Invalid load type";
    case CR_BUFFER_SMALL:             return "Buffer too small";
    case CR_NO_ARBITRATOR:            return "No arbitrator";
    case CR_NO_REGISTRY_HANDLE:       return "No registry handle";
    case CR_REGISTRY_ERROR:           return "Registry error";
    case CR_INVALID_DEVICE_ID:        return "Invalid device ID";
    case CR_INVALID_DATA:             return "Invalid data";
    case CR_INVALID_API:              return "Invalid API";
    case CR_DEVLOADER_NOT_READY:      return "Device loader not ready";
    case CR_NEED_RESTART:             return "Need restart";
    case CR_NO_MORE_HW_PROFILES:      return "No more hardware profiles";
    case CR_DEVICE_NOT_THERE:         return "Device not there";
    case CR_NO_SUCH_VALUE:            return "No such value";
    case CR_WRONG_TYPE:               return "Wrong type";
    case CR_INVALID_PRIORITY:         return "Invalid priority";
    case CR_NOT_DISABLEABLE:          return "Not disableble";
    case CR_FREE_RESOURCES:           return "Free resources";
    case CR_QUERY_VETOED:             return "Query vetoed";
    case CR_CANT_SHARE_IRQ:           return "Cannot share IRQ";
    case CR_NO_DEPENDENT:             return "No dependent";
    case CR_SAME_RESOURCES:           return "Same resources";
    case CR_NO_SUCH_REGISTRY_KEY:     return "No such registry key";
    case CR_INVALID_MACHINENAME:      return "Invalid machine name";
    case CR_REMOTE_COMM_FAILURE:      return "Remote communication failure";
    case CR_MACHINE_UNAVAILABLE:      return "Machine unavailable";
    case CR_NO_CM_SERVICES:           return "No ConfigManager services";
    case CR_ACCESS_DENIED:            return "Access denied";
    case CR_CALL_NOT_IMPLEMENTED:     return "Call not implemented";
    case CR_INVALID_PROPERTY:         return "Invalid property";
    case CR_DEVICE_INTERFACE_ACTIVE:  return "Device interface active";
    case CR_NO_SUCH_DEVICE_INTERFACE: return "No such device interface";
    case CR_INVALID_REFERENCE_STRING: return "Invalid reference string";
    case CR_INVALID_CONFLICT_LIST:    return "Invalid conflict list";
    case CR_INVALID_INDEX:            return "Invalid index";
    case CR_INVALID_STRUCTURE_SIZE:   return "Invalid structure size";
    default:                          return "Configuration Manager error";
    }
}

inline char const *ConfigManagerErrorCategory::name() const noexcept
{
    return "PnP Configuration Manager";
}

inline std::string ConfigManagerErrorCategory::message(int error) const
{
    return "PnP Configuration Manager error code " + std::to_string(error) + ": " + configurationManagerErrorMessage(error);
}

#endif          // !defined(NV_STRAPS_REBAR_CONFIG_MANAGER_ERROR_H)
