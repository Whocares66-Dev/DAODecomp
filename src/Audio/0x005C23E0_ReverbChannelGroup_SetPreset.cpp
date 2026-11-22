#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Preserve the original temporary cleanup without the STL destructor reset stores.
struct Utf8Temporary {
    char storage[sizeof(std::string)];
    __forceinline std::string& value() { return *(std::string*)storage; }
    __forceinline Utf8Temporary(ECBase::ECString* source) throw() {
        new (storage) std::string(source->ToUtf8());
    }
    __forceinline ~Utf8Temporary() {
        if (value().capacity() >= 16) ::operator delete((void*)value().c_str());
    }
};
struct ReverbPresetName : ECBase::ECString {
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString& right);
};
struct FMOD_REVERB_PROPERTIES {
    int Instance, Environment;
    float EnvSize, EnvDiffusion;
    int Room, RoomHF, RoomLF;
    float DecayTime, DecayHFRatio, DecayLFRatio;
    int Reflections;
    float ReflectionsDelay;
    float ReflectionsPan[3];
    int Reverb;
    float ReverbDelay;
    float ReverbPan[3];
    float EchoTime, EchoDepth, ModulationTime, ModulationDepth;
    float AirAbsorptionHF, HFReference, LFReference, RoomRolloffFactor;
    float Diffusion, Density;
    unsigned Flags;
};
struct FMOD_EVENTSYSTEM;
struct FMOD_EVENTSYSTEM_VTABLE {
    void* pad[23];
    int (__stdcall* setReverbProperties)(FMOD_EVENTSYSTEM*, const FMOD_REVERB_PROPERTIES*);
    void* unk60;
    int (__stdcall* getReverbPreset)(FMOD_EVENTSYSTEM*, const char*, FMOD_REVERB_PROPERTIES*, int);
};
struct FMOD_EVENTSYSTEM { FMOD_EVENTSYSTEM_VTABLE* vtbl; };
extern FMOD_EVENTSYSTEM* g_fmodEventSystem;
class ReverbChannelGroup {
public:
    int pad0[2];
    ReverbPresetName name;
    FMOD_REVERB_PROPERTIES presetA, presetB, presetC;
    float fadeTime198;
    int pad19C;
    int mode1A0;
    bool SetPreset(ECBase::ECString* nameWString, float fadeGate, float unused);
};
// FUNCTION: 0x005C23E0
bool ReverbChannelGroup::SetPreset(ECBase::ECString* nameWString, float fadeGate, float unused)
{
    FMOD_EVENTSYSTEM* fmod = g_fmodEventSystem;
    if (!fmod) return false;
    FMOD_REVERB_PROPERTIES p = {0, -1, 7.5f, 1.0f, -10000, -10000, 0, 1.0f, 1.0f, 1.0f, -2602, 0.007f,
        {0.0f,0.0f,0.0f}, 200, 0.011f, {0.0f,0.0f,0.0f}, 0.25f, 0.0f, 0.25f, 0.0f,
        -5.0f, 5000.0f, 250.0f, 0.0f, 0.0f, 0.0f, 0x33f};
    if (nameWString->layout().unk14) {
        if (*nameWString == L"force_generic") {
            FMOD_REVERB_PROPERTIES g = {0, 0, 7.5f, 1.0f, -1000, -100, 0, 1.49f, 0.83f, 1.0f, -2602, 0.007f,
                {0.0f,0.0f,0.0f}, 200, 0.011f, {0.0f,0.0f,0.0f}, 0.25f, 0.0f, 0.25f, 0.0f,
                -5.0f, 5000.0f, 250.0f, 0.0f, 100.0f, 100.0f, 0x3f};
            p = g;
        } else {
            Utf8Temporary holder(nameWString);
            std::string& tmp = holder.value();
            fmod->vtbl->getReverbPreset(fmod, tmp.c_str(), &p, 0);
        }
    }
    name.FUN_004C2AB0(*nameWString);
    int m = mode1A0;
    if (m > 0) {
      if (m > 3) return false;
        fadeTime198 = 1.0f;
        p.Instance = m - 1;
        presetA = p;
        int result;
        if (fadeGate == 0.0f) {
            presetB = p;
            presetC = p;
            result = fmod->vtbl->setReverbProperties(fmod, &p);
        } else {
            presetB = presetC;
            result = 0;
        }
        return result == 0;
    }
    return false;
}
