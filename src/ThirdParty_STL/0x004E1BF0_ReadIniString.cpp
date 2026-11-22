#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}
extern const wchar_t* DAT_00BF4890;
// FUNCTION: 0x004E1BF0
bool __stdcall ReadIniString(ECBase::ECString* out, const ECBase::ECString* file, const ECBase::ECString* section, const ECBase::ECString* key)
{
    wchar_t buffer[256];
    DWORD length = GetPrivateProfileStringW(section->c_str(), key->c_str(), L"", buffer, 512, file->c_str());
    if (length == 255 || length == 254) return false;
    out->Assign(buffer);
    if (*out == DAT_00BF4890) out->Assign(L"");
    return length > 0 ? 1 : 0;
}

