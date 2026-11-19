namespace NXU {
class CookingInterface {
public:
    virtual void vf00() {}
    virtual void vf04() {}
    virtual void vf08() {}
    virtual void vf0C() {}
    virtual void vf10() {}
    virtual void vf14() {}
    virtual bool vf18(void* a, void* b) { return false; }
};

bool hasCookingLibrary();
bool __cdecl CookConvexMesh(void* param_1, void* param_2);
}

extern NXU::CookingInterface* DAT_00c3ec28;

// FUNCTION: 0x008D8970
bool __cdecl NXU::CookConvexMesh(void* param_1, void* param_2) {
    hasCookingLibrary();
    if (DAT_00c3ec28 == 0) {
        return false;
    }
    return DAT_00c3ec28->vf18(param_1, param_2);
}
