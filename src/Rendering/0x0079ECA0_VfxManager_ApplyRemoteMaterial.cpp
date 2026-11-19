typedef int (__thiscall *IntSlotFn)(void*);
typedef void* (__thiscall *PtrSlotFn)(void*);
typedef void (__thiscall *RemoteFn)(void*, int);

class CCVisualEffect {
public:
    char pad0[0x440];
    bool flag440;
    char pad1[0xf];
    unsigned int objectId;
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static VfxManager* Get();
    CCVisualEffect* Find(unsigned int id);
    static void __stdcall ApplyRemoteMaterial(unsigned int effectHandle);
};

// FUNCTION: 0x0079ECA0
void __stdcall VfxManager::ApplyRemoteMaterial(unsigned int effectHandle)
{
    CCVisualEffect* effect = VfxManager::Get()->Find(effectHandle);
    if (effect != 0 && effect->flag440) {
        unsigned int id = effect->objectId;
        void* obj = (void*)g_clientExoApp->GetObjectById(id);
        if (obj != 0) {
            int iVar3 = ((IntSlotFn)(*(void***)effect)[0x43])(effect);
            void* p = ((PtrSlotFn)(*(void***)obj)[0x43])(obj);
            if (p != 0 && iVar3 != 0) {
                ((RemoteFn)(*(void***)p)[0x4f])(p, iVar3);
            }
        }
    }
}
