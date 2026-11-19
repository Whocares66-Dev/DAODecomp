// Candidate for 0x005D5CD0 CClientExoApp::GetControlledCreatureAreaId.

class CCreature {
public:
    char pad0[0x254];
    unsigned int areaId;
};

class CClientExoApp {
public:
    CCreature* GetControlledCreature();
    unsigned int GetControlledCreatureAreaId();
};

// FUNCTION: 0x005D5CD0
unsigned int CClientExoApp::GetControlledCreatureAreaId()
{
    unsigned int r = 0xffffffff;
    CCreature* c = GetControlledCreature();
    if (c != 0) {
        r = c->areaId;
    }
    return r;
}
