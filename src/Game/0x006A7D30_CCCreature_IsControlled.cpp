// Candidate for 0x006A7D30 CCCreature::IsControlled.

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientExoApp {
public:
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[1];
    SmartData::Attribute attribute;   // 0x004
    bool IsControlled();
};

// FUNCTION: 0x006A7D30
bool CCCreature::IsControlled()
{
    int a = attribute.Get();
    if (a == g_clientExoApp->GetControlledCreatureId()) return true;
    return false;
}
