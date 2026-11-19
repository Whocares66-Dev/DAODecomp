// Candidate for 0x0066DA00 MapLocation::SetStatus. Check: python tools/daocheck.py <this file>

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int v);
    T Get();
    void* observableVftable;
    void* observers;
    T value;
};
}

class MapLocation {
public:
    char pad0[0x74];
    SmartData::Attribute<int> type;
    int terrain;
    SmartData::Attribute<int> state;
    SmartData::Attribute<int> lastState;
    char pad1[0x1A8 - 0xA8];
    SmartData::Attribute<bool> recentlyActivated;
    unsigned char activatedOnce;
    void SetStatus(int status, bool flag);
};

// FUNCTION: 0x0066DA00
void MapLocation::SetStatus(int status, bool flag)
{
    if (activatedOnce == 0) {
        int s = state.Get();
        if (s != 2 && status == 2) {
            activatedOnce = 1;
            if (!flag)
                recentlyActivated.vf54(1);
        }
    }
    SmartData::Attribute<int>* a = &state;
    if (status != a->Get()) {
        int* pv = a ? &a->value : 0;
        lastState.value = *pv;
        void** po = a ? &a->observableVftable : 0;
        lastState.observers = po[1];
        a->vf54(status);
    }
}
