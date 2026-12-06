#include "ATL/CW2AEX.h"
#include <windows.h>

namespace ATL
{
// ATL <statreg.h> CRegParser registry-script keyword constants (GOG .rdata 0x00AE87BC..0x00AE883B).
extern const wchar_t *const szStringVal = L"S";
extern const wchar_t *const multiszStringVal = L"M";
extern const wchar_t *const szDwordVal = L"D";
extern const wchar_t *const szBinaryVal = L"B";
extern const wchar_t *const szValToken = L"Val";
extern const wchar_t *const szForceRemove = L"ForceRemove";
extern const wchar_t *const szNoRemove = L"NoRemove";
extern const wchar_t *const szDelete = L"Delete";
} // namespace ATL

// FUNCTION: 0x00474E30 ATL::AtlConvAllocMemory<char>
template void ATL::AtlConvAllocMemory(char **, int, char *, int);

// FUNCTION: 0x00477F40 ATL::CW2AEX<128>::~CW2AEX
template __declspec(noinline) ATL::CW2AEX<128>::~CW2AEX();

// FUNCTION: 0x00477F60 ATL::CW2AEX<128>::Init
template void ATL::CW2AEX<128>::Init(const wchar_t *, unsigned int);
