// Candidate for 0x007A1820 EffectsManager::InitHandlerTables.

void* __cdecl operator_new(unsigned int size);

struct Stub {
    static int ReturnZero_8();
    static int ReturnTrue_8();
    static int ReturnTrue_8_alt();
};

class EffectsManager {
public:
    void InitHandlerTables();
    static int __stdcall ApplyInteractiveMarker(void* holder, void* effect);
    static int __stdcall RemoveInteractiveMarker(void* holder, void* effect);
    static int __stdcall ApplyVisualEffect(void* holder, void* effect);
    static int __stdcall RemoveVisualEffect(void* holder, void* effect);
    static int __stdcall ApplyAreaOfEffect(void* holder, void* effect);
    static int __stdcall RemoveAreaOfEffect(void* holder, void* effect);
    static int __stdcall ApplyCameraShake(void* holder, void* effect);
    static int __stdcall ApplyDeathEffectHandler(void* holder, void* effect);
    static int __stdcall RemoveDeathEffectHandler(void* holder, void* effect);
    static int __stdcall ApplyParalyze(void* holder, void* effect);
    static int __stdcall RemoveParalyze(void* holder, void* effect);
    static int __stdcall ApplyMovementRate(void* holder, void* effect);
    static int __stdcall RemoveMovementRate(void* holder, void* effect);
    static int __stdcall ApplyAlpha(void* holder, void* effect);
    static int __stdcall RemoveAlpha(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A1820
void EffectsManager::InitHandlerTables()
{
    applyHandlers = (void**)operator_new(0x30);
    removeHandlers = (void**)operator_new(0x30);
    for (int i = 0; i < 0x30; i += 4) {
        *(int*)((char*)applyHandlers + i) = 0;
        *(int*)((char*)removeHandlers + i) = 0;
    }
    applyHandlers[1] = (void*)Stub::ReturnZero_8;
    removeHandlers[1] = (void*)Stub::ReturnTrue_8;
    applyHandlers[2] = (void*)ApplyInteractiveMarker;
    removeHandlers[2] = (void*)RemoveInteractiveMarker;
    applyHandlers[4] = (void*)ApplyVisualEffect;
    removeHandlers[4] = (void*)RemoveVisualEffect;
    applyHandlers[5] = (void*)ApplyAreaOfEffect;
    removeHandlers[5] = (void*)RemoveAreaOfEffect;
    applyHandlers[6] = (void*)ApplyCameraShake;
    removeHandlers[6] = (void*)Stub::ReturnTrue_8_alt;
    applyHandlers[7] = (void*)ApplyDeathEffectHandler;
    removeHandlers[7] = (void*)RemoveDeathEffectHandler;
    applyHandlers[8] = (void*)ApplyParalyze;
    removeHandlers[8] = (void*)RemoveParalyze;
    applyHandlers[9] = (void*)ApplyMovementRate;
    removeHandlers[9] = (void*)RemoveMovementRate;
    applyHandlers[11] = (void*)ApplyMovementRate;
    removeHandlers[11] = (void*)RemoveMovementRate;
    applyHandlers[10] = (void*)ApplyAlpha;
    removeHandlers[10] = (void*)RemoveAlpha;
}
