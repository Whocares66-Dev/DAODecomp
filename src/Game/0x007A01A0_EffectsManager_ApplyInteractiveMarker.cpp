// Candidate for 0x007A01A0 EffectsManager::ApplyInteractiveMarker.

class CDataArrays {
public:
    void SetInteger(int index, int value);
};

class Stub {
public:
    char GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x1D8];
};

extern CClientOptions* g_ClientOptions;

class EffectsManager {
public:
    EffectsManager();
    void MarkStaticsInitialized();
    float GetEffectFloatProduct(void* holder, int type, float initial, int excludedId);
    int ApplyAlpha(void* holder, void* effect);
    int ApplyVisualEffect(void* holder, void* effect);
    int ApplyInteractiveMarker(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A01A0
int EffectsManager::ApplyInteractiveMarker(void* holder, void* effect)
{
    if (effect != 0) {
        ((CDataArrays*)effect)->SetInteger(0, 0x47b);
        char on = ((Stub*)((char*)g_ClientOptions + 0x1D8))->GetByte_0xC();
        if (on != 0) {
            return ApplyVisualEffect(holder, effect);
        }
        return 0;
    }
    return 1;
}
