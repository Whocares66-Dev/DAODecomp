#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

#pragma pack(push, 1)
struct __declspec(align(1)) ResRef {
    int pad[16];
    char last;
    char* ToCString();
};
#pragma pack(pop)

class CCArea : public CGameObject {
public:
    int pad0[(0x80 - sizeof(CGameObject)) / 4];
    ResRef resRef;
    void GetDebugString(ECBase::ECString* text);
};

// FUNCTION: 0x0067AED0
void CCArea::GetDebugString(ECBase::ECString* text)
{
    CGameObject::GetDebugString(text);
    ResRef r = resRef;
    *text = (*text + L" ResRef:") + ECBase::ECString(r.ToCString());
}
