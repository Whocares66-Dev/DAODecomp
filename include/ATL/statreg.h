#pragma once
#include <wchar.h>

// ATL <statreg.h> registry-script keyword constants (included via <atlbase.h>
// in OnlineFeatures.cpp 0x00AE881C, HttpManager.cpp 0x00AEBA28, and
// LockerManager.cpp 0x00AEBE74).
namespace ATL
{
static const wchar_t *const szStringVal = L"S";
static const wchar_t *const multiszStringVal = L"M";
static const wchar_t *const szDwordVal = L"D";
static const wchar_t *const szBinaryVal = L"B";
static const wchar_t *const szValToken = L"Val";
static const wchar_t *const szForceRemove = L"ForceRemove";
static const wchar_t *const szNoRemove = L"NoRemove";
static const wchar_t *const szDelete = L"Delete";

class CRegParser
{
  public:
    static inline int VTFromRegType(const wchar_t *szValueType)
    {
        if (wcscmp(szValueType, szStringVal) == 0)
            return 8;
        if (wcscmp(szValueType, multiszStringVal) == 0)
            return 7;
        if (wcscmp(szValueType, szDwordVal) == 0)
            return 19;
        if (wcscmp(szValueType, szBinaryVal) == 0)
            return 2;
        return 0;
    }

    static inline bool IsRegistryKeyword(const wchar_t *szToken)
    {
        return wcscmp(szToken, szValToken) == 0 || wcscmp(szToken, szForceRemove) == 0 ||
               wcscmp(szToken, szNoRemove) == 0 || wcscmp(szToken, szDelete) == 0;
    }
};
} // namespace ATL
