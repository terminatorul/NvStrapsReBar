#if !defined(NV_STRAPS_REBAR_PLATFORM_ERROR_H)
#define NV_STRAPS_REBAR_PLATFORM_ERROR_H

#include <cerrno>
#include <string>
#include <system_error>

#if defined(WINDOWS) || defined(_WINDOWS) || defined(_WIN64) || defined(_WIN32)

#include <windows.h>

class PlatformErrorCategory: public std::error_category
{
public:
    char const* name() const noexcept override;
    std::string message(int error) const override;

protected:
    PlatformErrorCategory() = default;

    friend std::error_category const &platform_error_category();
};

inline std::error_category const &platform_error_category()
{
    static PlatformErrorCategory errorCategory;

    return errorCategory;
}

inline void check_last_error(DWORD dwLastError = ::GetLastError());
inline void check_last_error(DWORD dwLastError, char const* msg);
inline void check_last_error(DWORD dwLastError, std::string const& msg);
inline void check_last_error(char const *msg, DWORD dwLastError = ::GetLastError());
inline void check_last_error(std::string const &msg, DWORD dwLastError = ::GetLastError());

inline void check_last_error(DWORD dwLastError)
{
    if (dwLastError && !std::uncaught_exceptions())
        throw std::system_error(static_cast<int>(dwLastError), platform_error_category());
}

inline void check_last_error(DWORD dwLastError, char const* msg)
{
    if (dwLastError && !std::uncaught_exceptions())
        throw std::system_error(static_cast<int>(dwLastError), platform_error_category(), msg);
}

inline void check_last_error(DWORD dwLastError, std::string const& msg)
{
    if (dwLastError && !std::uncaught_exceptions())
        throw std::system_error(static_cast<int>(dwLastError), platform_error_category(), msg);
}

inline void check_last_error(char const *msg, DWORD dwLastError)
{
    if (dwLastError && !std::uncaught_exceptions())
        throw std::system_error(static_cast<int>(dwLastError), platform_error_category(), msg);
}

inline void check_last_error(std::string const &msg, DWORD dwLastError)
{
    if (dwLastError && !std::uncaught_exceptions())
        throw std::system_error(static_cast<int>(dwLastError), platform_error_category(), msg);
}

inline char const *PlatformErrorCategory::name() const noexcept
{
    return "winapi";
}

inline std::string PlatformErrorCategory::message(int error) const
{
    HLOCAL hLocal = nullptr;

    if (auto nLength = ::FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER, NULL, static_cast<DWORD>(error),
        MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL), static_cast<LPSTR>(static_cast<void *>(&hLocal)), 0, nullptr))
    {
        std::string result { static_cast<char const *>(static_cast<void *>(hLocal)), nLength };
        ::LocalFree(hLocal);
        return result;
    }
    else
    {
        auto dwFormatMessageError = ::GetLastError();
        ::LocalFree(hLocal);
        return "Windows API error code " + std::to_string(error) + " (FormatMessage failed with " + std::to_string(dwFormatMessageError) + ")";
    }
}

#else

inline std::error_category const &platform_error_category()
{
    return std::system_category();
}

inline void check_last_error(int errnum = errno)
{
    if (errnum && !std::uncaught_exceptions())
        throw std::system_error(errnum, std::system_category());
}

inline void check_last_error(int errnum, char const *msg)
{
    if (errnum && !std::uncaught_exceptions())
        throw std::system_error(errnum, std::system_category(), msg);
}

inline void check_last_error(int errnum, std::string const &msg)
{
    if (errnum && !std::uncaught_exceptions())
        throw std::system_error(errnum, std::system_category(), msg);
}

inline void check_last_error(char const *msg, int errnum = errno)
{
    if (errnum && !std::uncaught_exceptions())
        throw std::system_error(errnum, std::system_category(), msg);
}

inline void check_last_error(std::string const &msg, int errnum = errno)
{
    if (errnum && !std::uncaught_exceptions())
        throw std::system_error(errnum, std::system_category(), msg);
}

#endif

#endif          // !defined(NV_STRAPS_REBAR_PLATFORM_ERROR_H)
