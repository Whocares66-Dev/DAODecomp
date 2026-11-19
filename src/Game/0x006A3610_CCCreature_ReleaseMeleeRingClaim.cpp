class CCCreature;

namespace SmartData {
class Attribute {
public:
    int value;
    unsigned int Get();
};
}

class MeleeRings {
public:
    int pad0[4];
    void ReleaseClaim(unsigned int id);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[1];
    SmartData::Attribute attribute;
    int pad1[(0xB44 - 0x8) / 4];
    MeleeRings meleeRings;
    void ReleaseMeleeRingClaim(int targetId);
};

// FUNCTION: 0x006A3610
void CCCreature::ReleaseMeleeRingClaim(int targetId)
{
    CCCreature* target = g_clientExoApp->GetCreatureById(targetId);
    if (target != 0)
    {
        unsigned int id = attribute.Get();
        target->meleeRings.ReleaseClaim(id);
    }
}
