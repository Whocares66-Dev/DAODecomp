namespace NXU {
bool hasCookingLibrary();

class CookingInterface {
public:
    virtual ~CookingInterface() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual bool cookTriangleMesh(void* desc, void* stream) = 0;
};

extern CookingInterface* DAT_00c3ec28;

bool CookTriangleMesh(void* param_1, void* param_2);
}

// FUNCTION: 0x008D8A00
bool NXU::CookTriangleMesh(void* param_1, void* param_2) {
    hasCookingLibrary();
    if (DAT_00c3ec28 == 0) {
        return false;
    }
    return DAT_00c3ec28->cookTriangleMesh(param_1, param_2);
}
