#include "CRules.h"  // verified class header (tools/adopt.py)
#include "SoundEventInstance.h"
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"
#include <xmmintrin.h>

extern CRules* g_rules;

class SoundManager {
public:
    char pad0[0x28];
    float stealthVolumeDb;
    float conversationDistanceScale;
    unsigned char field_0x30;
    unsigned char field_0x31;
    char pad1[2];
    int maxAmbientVoices;
    float listenerBalance;
    unsigned char field_0x3c;
    char pad2[3];
    int field_0x40;
    int field_0x44;
    int field_0x48;
    int field_0x4c;
    int field_0x50;

    bool LoadSoundSettings();
};

class Audio {
public:
    float DecibelsToGain(float decibels);
    static float __stdcall VolumeSliderToDecibels(float slider);
};

class MusicController {
public:
    int pad0[0x24];
    bool initialised;
    bool musicDisabled;
    bool Initialize(bool musicDisabled);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class SoundEmitter { public:
 void FlushTransformToInstances();
 int pad0[7]; unsigned char registered, dirty; short unk1E;
 ECBase::ECDynArray<SoundEventInstance*> instances;
 Math::Vector4f position, direction, velocity;
};

// From src/Audio/0x005B5F20_SoundManager_LoadSoundSettings.cpp
// FUNCTION: 0x005B5F20
bool SoundManager::LoadSoundSettings()
{
    CRules* r = g_rules;
    if (r) {
        GdaStore* store = r->gdaStore;
        if (store) {
            float fv;
            C2DASource* t = store->FindTable(0x111);
            if (!t) return false;
            {
                t->GetFloatByRowId(0, 0x3fc13de1, &stealthVolumeDb);
                bool ok = t->GetFloatByRowId(1, 0x3fc13de1, &fv);
                if (ok) {
                    maxAmbientVoices = (int)fv;
                }
                ok = t->GetFloatByRowId(9, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok) {
                    field_0x30 = 1;
                }
                t->GetFloatByRowId(0xe, 0x3fc13de1, &conversationDistanceScale);
                ok = t->GetFloatByRowId(0xf, 0x3fc13de1, &fv);
                if (fv > 0.0f && ok) {
                    field_0x31 = 1;
                }
                ok = t->GetFloatByRowId(0x14, 0x3fc13de1, &fv);
                if (ok && (field_0x3c = 0, fv > 0.0f)) {
                    field_0x3c = 1;
                }
                t->GetFloatByRowId(0x11, 0x3fc13de1, &listenerBalance);
                C2DASource* t2 = store->FindTable(0x112);
                if (!t2) return false;
                {
                    t2->GetIntByRowId(0, 0x3fc13de1, &field_0x40);
                    t2->GetIntByRowId(1, 0x3fc13de1, &field_0x44);
                    t2->GetIntByRowId(5, 0x3fc13de1, &field_0x4c);
                    t2->GetIntByRowId(6, 0x3fc13de1, &field_0x50);
                    return t2->GetIntByRowId(10, 0x3fc13de1, &field_0x48);
                }
            }
        }
    }
    return false;
}

// From src/Audio/0x005B6180_SoundEventInstance_LessByDistance.cpp
// FUNCTION: 0x005B6180
bool __cdecl LessByDistance(void* a, void* b)
{
    if (((SoundEventInstance*)a)->listenerDistance < ((SoundEventInstance*)b)->listenerDistance)
        return true;
    return false;
}

// From src/Audio/0x005B61B0_Audio_VolumeSliderToDecibels.cpp
// FUNCTION: 0x005B61B0
float __stdcall Audio::VolumeSliderToDecibels(float slider)
{
    static float s_fullVolumeSliderThreshold = 9.99f;
    float result = -60.0f;
    if (s_fullVolumeSliderThreshold < slider) {
        result = 0.0f;
    } else {
        if (slider > 0.01f) {
            result = (float)((10.0 - slider) * -3.0);
        }
    }
    return result;
}

// From src/Audio/0x005B6CB0_MusicController_Initialize.cpp
// FUNCTION: 0x005B6CB0
bool MusicController::Initialize(bool musicDisabled)
{
    this->musicDisabled = musicDisabled;
    this->initialised = true;
    return true;
}

// From src/Audio/0x005B7710_SoundEmitter_FlushTransformToInstances.cpp
// FUNCTION: 0x005B7710
void SoundEmitter::FlushTransformToInstances() {
 unsigned count = instances.size();
 for (unsigned i=0; i<count; ++i) {
  SoundEventInstance* inst = (*instances.GetOrDefault(i));
  if (inst && dirty) {
   inst->Set3DPosition(&position);
   inst->Set3DOrientation(&direction);
   inst->Set3DVelocity(&velocity);
  }
 }
 dirty = 0;
}
