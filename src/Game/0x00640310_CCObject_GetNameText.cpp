#include "Stub.h"
// Candidate for 0x00640310 CCObject::GetNameText. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <LocString.h>


class CCObject {
public:
    int pad0[0x35];
    Stub nameAttribute;
    void* GetNameText();
};

// FUNCTION: 0x00640310
void* CCObject::GetNameText()
{
    LocString* s = ((LocString*)(nameAttribute.GetAddress_0xC()));
    return s->GetText();
}
