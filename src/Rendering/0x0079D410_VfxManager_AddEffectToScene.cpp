// Candidate for 0x0079D410 VfxManager::AddEffectToScene

// One stand-in virtual layout covers every object this function calls through:
// the slots are named by their byte offset in the vtable.
class Virt {
public:
    virtual void* v00(); virtual void* v04(); virtual void* v08(); virtual void* v0C();
    virtual void* v10(); virtual void* v14(); virtual void* v18(); virtual void* v1C();
    virtual void* v20(); virtual void* v24(); virtual void* v28(); virtual void* v2C();
    virtual void* v30(); virtual void* v34(); virtual void* v38(); virtual void* v3C();
    virtual void* v40(); virtual void* v44(); virtual void* v48(); virtual void* v4C();
    virtual void* v50(); virtual void* v54(); virtual void* v58(); virtual void* v5C();
    virtual void* v60(); virtual void* v64(); virtual void* v68(); virtual void* v6C();
    virtual void* v70(); virtual void* v74(); virtual void* v78(); virtual void* v7C();
    virtual void* v80(); virtual void* v84(); virtual void* v88(); virtual void* v8C();
    virtual void* v90(); virtual void* v94(); virtual void* v98(); virtual void* v9C();
    virtual void* vA0(); virtual void* vA4(); virtual void* vA8(); virtual void* vAC();
    virtual void* vB0(); virtual void* vB4(); virtual void* vB8(); virtual void* vBC();
    virtual void* vC0(); virtual void* vC4(); virtual void* vC8(); virtual void* vCC();
    virtual void* vD0(); virtual void* vD4(); virtual void* vD8(); virtual void* vDC();
    virtual void* vE0(); virtual void* vE4(); virtual void* vE8(); virtual void* vEC();
    virtual void* vF0(); virtual void* vF4(); virtual void* vF8(); virtual void* vFC();
    virtual void* v100(); virtual void* v104(void* scene);
};

class AnimBase {
public:
    void* GetSceneInstance();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern Virt* g_graphics;
extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static bool __stdcall AddEffectToScene(void* effect, void* ownerInterface);
};

// FUNCTION: 0x0079D410
bool __stdcall VfxManager::AddEffectToScene(void* effect, void* ownerInterface)
{
    void* scene = g_graphics->v24();
    if (ownerInterface != 0) {
        scene = ((Virt*)((char*)ownerInterface - 8))->vA4();
    }
    else {
        int ownerId = *(int*)((char*)effect + 0x450);
        if (ownerId != -1) {
            Virt* obj = (Virt*)g_clientExoApp->GetGameObjectById(ownerId);
            if (obj != 0) {
                if (obj->v18() != 0) {
                    AnimBase* anim = (AnimBase*)((Virt*)((char*)obj->v18() + 0x70))->v60();
                    if (anim != 0) {
                        scene = anim->GetSceneInstance();
                    }
                }
                else {
                    if (obj->v08() != 0) {
                        scene = *(void**)((char*)obj->v08() + 0x62c);
                    }
                }
            }
        }
    }
    if (scene != 0) {
        ((Virt*)effect)->v104(scene);
        return true;
    }
    return false;
}
