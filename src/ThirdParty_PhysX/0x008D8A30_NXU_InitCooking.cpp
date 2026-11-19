namespace NXU {
bool hasCookingLibrary();

class NxCookingInterface {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual bool slot3(int a, int b) = 0;
};

extern NxCookingInterface* DAT_00C3EC28;

// FUNCTION: 0x008D8A30
bool InitCooking() {
    hasCookingLibrary();
    NxCookingInterface* c = DAT_00C3EC28;
    if (c == 0) {
        return false;
    }
    return c->slot3(0, 0);
}
}
