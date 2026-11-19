class CDataArrays {
public:
    int GetFlag(int index);
};

struct EffectObject {
    char pad0[0x24];
    int type;
    char pad1[0x54 - 0x28];
    CDataArrays arrays;
};

class EffectsManager {
public:
    static int __stdcall IsHeldOrNonVisualEffect(void* effect);
};

// FUNCTION: 0x0079F380
int __stdcall EffectsManager::IsHeldOrNonVisualEffect(void* effect)
{
    EffectObject* e = (EffectObject*)effect;
    int type = e->type;
    bool isOne = e->arrays.GetFlag(5) == 1;
    if (type == 4 && !isOne) {
        return 0;
    }
    return 1;
}
