namespace NXU {
bool hasCookingLibrary();

class CookingLibrary {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual bool slot7(void* a, void* b);
};

extern CookingLibrary* DAT_00c3ec28;

// FUNCTION: 0x008D89A0
bool CookClothMesh(void* a, void* b)
{
    bool ok = hasCookingLibrary();
    if (DAT_00c3ec28 == 0) {
        return false;
    }
    return DAT_00c3ec28->slot7(a, b);
}
}
