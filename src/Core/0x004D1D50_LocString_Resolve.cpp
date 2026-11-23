#include <windows.h>
#define STDWSTRING_GS_BUFFER
#define LOCSTRING_ASSIGN
#include "LocString.h"
#define wstring VCWString
#include "ECBase/ECString.h"
#include <vector>
#undef wstring

// Isolate the independent verified header's legacy container and string declarations.
namespace TlkStd { using namespace std; }
#define std TlkStd
#define ECString TlkECString
#define Stub TlkStub
#include "CTlkTable.h"
#undef Stub
#undef ECString
#undef std

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientOptions {
public:
    int pad0[0x674 / 4];
    Stub stub674;
};

__forceinline bool lookup(CTlkTable* table, unsigned id, unsigned char flag, std::wstring* s) {
    table->unk1C = flag;
    return table->GetString(id, (ECBase::TlkECString*)s, 0);
}
extern CTlkTable* g_tlkTable;
extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x004D1D50
void LocString::Resolve()
{
    std::wstring s;
    if (g_tlkTable != 0) {

        if (lookup(g_tlkTable, stringId, tlkFlag, &s)) {
            text = s;
            if (g_ClientOptions != 0 && g_ClientOptions->stub674.GetByte_0xC() != 0
                && (int)stringId != -1 && stringId != 0 && text.size != 0) {
                std::wstring copy(text);
                const wchar_t* p = *(wchar_t**)copy.buf;
                if (copy.cap < 8)
                    p = copy.buf;
                ECBase::ECString::Format(&text, (unsigned short*)L"{%u - %ls}", stringId, p);
            }
            resolved = 1;
            hasText = 1;
            return;
        }
    }
    ((ECBase::ECString*)&text)->Assign(L"");
    resolved = 0;
    hasText = 0;
}

