#include "SoundDuck.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"



__declspec(noinline) bool SoundDuck::Update(float dt)
{
    switch (state) {
    case 3:
        time += dt;
        gainNow = gain + ((1.0f - gain) * time) / release;
        pitchNow = (1.0f - time / attack) * pitch;
        if (time > release) {
            state = 4;
            gainNow = 1.0f;
            pitchNow = 0.0f;
            return true;
        }
        break;
    case 2:
        if (eventStopped != 0) {
            time += dt;
            if (hold <= time) {
                state = 3;
                time = 0.0f;
                return false;
            }
        }
        break;
    case 1:
        time += dt;
        gainNow = 1.0f - ((1.0f - gain) * time) / attack;
        pitchNow = (time * pitch) / attack;
        if (time > attack) {
            state = 2;
            gainNow = gain;
            pitchNow = pitch;
            time = 0.0f;
        }
        break;
    }
    return false;
}

class SoundManager {
public:
    static SoundManager* Get();
    bool SetCategory(void* name, float* gain, float* volume, float* pitch);
};

class SoundEventInstance {
public:
    char pad1[0x78];
    ECBase::ECDynArray<SoundDuck*> ducks;

    unsigned char UpdateDucks(float dt);
};

// FUNCTION: 0x005B90E0
unsigned char SoundEventInstance::UpdateDucks(float dt)
{
    unsigned char result = 1;
    unsigned count = ducks.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundDuck* d = *ducks.GetOrDefault(i);
        if (d != 0) {
            d->Update(dt);
            if (!SoundManager::Get()->SetCategory(d, &d->gainNow, 0, &d->pitchNow))
                result = 0;
        }
    }
    return result;
}
