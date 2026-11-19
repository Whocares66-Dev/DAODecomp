// Candidate for 0x007A0520 EffectsManager::RemoveAreaOfEffect.

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    void SetObject(int a, int b);
};

class EffectsManager {
public:
    int RemoveVisualEffect(void* holder, void* effect);
    int RemoveAreaOfEffect(void* holder, void* effect);
};

// FUNCTION: 0x007A0520
int EffectsManager::RemoveAreaOfEffect(void* holder, void* effect)
{
    typedef int (__thiscall *HolderFn)(void*);
    int id = ((HolderFn)(*(void***)holder)[8])(holder);
    unsigned int obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0 && effect != 0) {
        typedef void* (__thiscall *ObjFn)(void*);
        unsigned int target = g_clientExoApp->GetGameObjectById(((int*)effect)[0x1e]);
        if (target != 0) {
            void* inner = ((ObjFn)(*(void***)target)[3])((void*)target);
            if (inner != 0) {
                ((int*)inner)[0x127] = -1;
                typedef void (__thiscall *VoidFn)(void*, int);
                ((VoidFn)(*(void***)inner)[0x198 / 4])(inner, 0);
            }
        }
        ((int*)effect)[0x1e] = -1;
        ((CDataArrays*)effect)->SetObject(0, -1);
        RemoveVisualEffect(holder, effect);
    }
    return 1;
}
