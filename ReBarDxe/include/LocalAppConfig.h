#if !defined(NV_STRAPS_REBAR_LOCAL_APP_CONFIG_H)
#define NV_STRAPS_REBAR_LOCAL_APP_CONFIG_H

#if defined(UEFI_SOURCE) || defined(EFIAPI)
# include <Uefi.h>
    typedef UINT8 BYTE;
    typedef EFI_STATUS ERROR_CODE;
    enum ErrorCodeConstants
    {
	ERROR_CODE_SUCCESS = (ERROR_CODE)EFI_SUCCESS
    };
#else
# if defined(WINDOWS) || defined(_WINDOWS) || defined(_WIN64) || defined(_WIN32)
#  include <windef.h>
#  include <winerror.h>
#  define WINDOWS_SOURCE
    typedef DWORD ERROR_CODE;
    enum ErrorCodeConstants
    {
	ERROR_CODE_SUCCESS = (ERROR_CODE)ERROR_SUCCESS
    };
# else
#  include <errno.h>
#  include <stdio.h>
#  include <stdint.h>
    typedef unsigned char BYTE;
    typedef uint8_t  UINT8;
    typedef uint16_t UINT16;
    typedef uint32_t UINT32;
    typedef uint64_t UINT64;
    typedef int errno_t;
    typedef errno_t ERROR_CODE;
    enum ErrorCodeConstants
    {
	ERROR_CODE_SUCCESS = (ERROR_CODE)0
    };
# endif
# define ARRAY_SIZE(Container) (sizeof(Container) / sizeof((Container)[0u]))
#endif

#if defined(__cplusplus)
#  include <cstdint>
#  include <limits>
    using UINTN = std::uintptr_t;
    using std::uint_least64_t;
    static_assert(std::numeric_limits<unsigned char>::radix == 2u, "Binary digits expected for char representation");
#else
# include <stdint.h>
# include <limits.h>
# include <errno.h>
    typedef uintptr_t UINTN;
#endif

enum SizeConstants
{
#if defined(__cplusplus)
    BYTE_BITSIZE = unsigned { std::numeric_limits<unsigned char>::digits },
#else
    BYTE_BITSIZE = (unsigned)CHAR_BIT,
#endif
    BYTE_BITMASK = (1u << BYTE_BITSIZE) - 1u,
    BYTE_SIZE = 1u,

    WORD_SIZE = 2u,
    WORD_BITSIZE = WORD_SIZE * BYTE_BITSIZE,
    WORD_BITMASK = (1u << WORD_BITSIZE) - 1u,

    DWORD_SIZE = 4u,
    DWORD_BITSIZE = DWORD_SIZE * BYTE_BITSIZE,
    // DWORD_BITMASK = ((uint_least64_t)1u << DWORD_BITSIZE) - 1u,	// end up with the wrong type (int)

    QWORD_SIZE = 8u,
    QWORD_BITSIZE = QWORD_SIZE * BYTE_BITSIZE
};

#if defined(__cplusplus)
static constexpr auto DWORD_BITMASK = static_cast<uint_least32_t>((static_cast<uint_least64_t>(1u) << DWORD_BITSIZE) - 1u);
#else
#define DWORD_BITMASK ((uint_least32_t)(((uint_least64_t)1u << DWORD_BITSIZE) - 1u))
#endif

#endif          // !defined(NV_STRAPS_REBAR_LOCAL_APP_CONFIG_H)
