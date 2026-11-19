// Candidate for 0x00695360 CCObject::RemoveVfx. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class VfxManager {
public:
    static VfxManager* Get();
    void Remove(int handle, int immediate);
};

class CCObject {
public:
    void RemoveVfx(int handle, int immediate);
};

// FUNCTION: 0x00695360
void CCObject::RemoveVfx(int handle, int immediate)
{
    VfxManager::Get()->Remove(handle, immediate);
}
