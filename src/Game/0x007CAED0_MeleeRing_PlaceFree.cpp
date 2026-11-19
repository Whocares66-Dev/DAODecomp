// Candidate for 0x007CAED0 MeleeRing::PlaceFree.

class MeleeRing {
public:
    class Place {
    public:
        char pad0[8];
        bool disabled;
        bool blocked;
        char pad1[2];
        unsigned int slot0c;
        unsigned int pad2;
        unsigned int slot14;
        unsigned int slot18;
        unsigned int slot1c;
    };
    static bool __stdcall PlaceFree(void* place, unsigned int id, bool nearOK);
};

// FUNCTION: 0x007CAED0
bool __stdcall MeleeRing::PlaceFree(void* place, unsigned int id, bool nearOK)
{
    MeleeRing::Place* p = (MeleeRing::Place*)place;
    if (p->disabled)
        return false;
    if (p->blocked && !nearOK)
        return false;
    if (p->slot0c != 0xffffffff && p->slot0c != id)
        return false;
    if (p->slot14 != 0xffffffff && p->slot14 != id)
        return false;
    if (p->slot1c != 0xffffffff && p->slot1c != id)
        return false;
    if (p->slot18 != 0xffffffff && p->slot18 != id)
        return false;
    return true;
}
