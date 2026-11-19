class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
};

class VfxManager {
public:
    static VfxManager* Get();
    void StartHeldEffect(unsigned int handle);
};

class EffectsManager {
public:
    static int __stdcall StartHeldVisualCallback(void* holder, void* effect);
};

// FUNCTION: 0x0079F3B0
int __stdcall EffectsManager::StartHeldVisualCallback(void* holder, void* effect)
{
    if (effect != 0) {
        CDataArrays* arr = (CDataArrays*)((char*)effect + 0x54);
        if (arr->GetInteger(2) != 0) {
            if (arr->GetInteger(5) == 1) {
                VfxManager::Get()->StartHeldEffect(*(unsigned int*)((char*)effect + 0x74));
                arr->SetInteger(5, 0);
            }
        }
    }
    return 3;
}
