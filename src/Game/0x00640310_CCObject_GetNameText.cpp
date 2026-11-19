// Candidate for 0x00640310 CCObject::GetNameText. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class LocString {
public:
    void* GetText();
};

class Stub {
public:
    LocString* GetAddress_0xC();
};

class CCObject {
public:
    int pad0[0x35];
    Stub nameAttribute;
    void* GetNameText();
};

// FUNCTION: 0x00640310
void* CCObject::GetNameText()
{
    LocString* s = nameAttribute.GetAddress_0xC();
    return s->GetText();
}
