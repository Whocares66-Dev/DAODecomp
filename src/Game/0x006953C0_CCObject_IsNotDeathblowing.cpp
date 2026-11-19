// Candidate for 0x006953C0 CCObject::IsNotDeathblowing. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    int GetCurrentCommandType();
};

class CCObjectInterface {
public:
    unsigned char IsNotDeathblowing();
};

// FUNCTION: 0x006953C0
unsigned char CCObjectInterface::IsNotDeathblowing()
{
    CCObject* obj = reinterpret_cast<CCObject*>(reinterpret_cast<char*>(this) - 0x70);
    return obj->GetCurrentCommandType() != 0x26;
}
