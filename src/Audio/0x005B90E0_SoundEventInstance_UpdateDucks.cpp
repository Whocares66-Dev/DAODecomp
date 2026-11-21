extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int alloc;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& slot(unsigned i) {
        if (first != 0 && i < size()) return ElementAt(i);
        return s_default;
    }
    static T s_default;
};
}

class SoundDuck {
public:
    char pad0[0x1c];
    float gain;
    float pitch;
    float attack;
    float hold;
    float release;
    int unk30;
    float time;
    float gainNow;
    float pitchNow;
    int state;
    unsigned char eventStopped;
    bool Update(float dt);
};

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
    std::vector<SoundDuck*> ducks;

    unsigned char UpdateDucks(float dt);
};

// FUNCTION: 0x005B90E0
unsigned char SoundEventInstance::UpdateDucks(float dt)
{
    SoundDuck** first = ducks.first;
    unsigned char result = 1;
    unsigned count = (first == 0) ? 0 : (unsigned)(ducks.last - first);
    for (unsigned i = 0; i < count; ++i) {
        SoundDuck* d = ducks.slot(i);
        if (d != 0) {
            d->Update(dt);
            if (!SoundManager::Get()->SetCategory(d, &d->gainNow, 0, &d->pitchNow))
                result = 0;
        }
    }
    return result;
}
