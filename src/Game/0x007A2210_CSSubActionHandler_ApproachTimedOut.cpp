// Candidate for 0x007A2210 CSSubActionHandler::ApproachTimedOut. Check: python tools/daocheck.py <this file>

class CDataArrays {
public:
    float GetFloat(int index);
};

class CCCreature {
public:
    bool UpdateApproachTimeout();
};

class CSSubActionHandler {
public:
    int pad0;
    static bool __stdcall ApproachTimedOut(void *creature, void *data);
};

// FUNCTION: 0x007A2210
bool __stdcall CSSubActionHandler::ApproachTimedOut(void *creature, void *data)
{
    CDataArrays *arrays = (CDataArrays *)data;
    if (arrays->GetFloat(5) > 0.0f) {
        CCCreature *c = (CCCreature *)creature;
        if (c->UpdateApproachTimeout()) {
            return true;
        }
    }
    return false;
}
