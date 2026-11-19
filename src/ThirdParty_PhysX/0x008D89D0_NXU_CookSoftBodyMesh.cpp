namespace NXU {
bool hasCookingLibrary();

class NxCookingInterface {
public:
    virtual ~NxCookingInterface() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual bool CookSoftBodyMesh(void* desc, void* stream) = 0;
};

extern NxCookingInterface* DAT_00C3EC28;

// FUNCTION: 0x008D89D0
bool CookSoftBodyMesh(void* desc, void* stream) {
    hasCookingLibrary();
    if (DAT_00C3EC28 == 0) {
        return false;
    }
    return DAT_00C3EC28->CookSoftBodyMesh(desc, stream);
}
}
