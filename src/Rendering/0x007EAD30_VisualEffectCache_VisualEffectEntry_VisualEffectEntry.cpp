#include <windows.h>

class Stub {
public:
    void ZeroDwords_4_8();
};

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class WStringArray {
public:
    WStringArray(unsigned int count = 0);
    ~WStringArray();
    int pad[2];
};

template<class T> class FixedArray {
public:
    FixedArray(unsigned int count = 0);
    ~FixedArray();
    int pad[2];
};

namespace TwoDimArrayCache {
class Entry {
public:
    Entry() { reinterpret_cast<Stub*>(this)->ZeroDwords_4_8(); }
    virtual ~Entry();
    virtual void Load() = 0;
    unsigned int key;
    unsigned int referenceCount;
};
}

namespace VisualEffectCache {
class VisualEffectEntry : public TwoDimArrayCache::Entry {
public:
    VisualEffectEntry();
    virtual ~VisualEffectEntry();
    virtual void Load();
    unsigned char unk0C;
    unsigned char pauseAnimate;
    unsigned char crustEffect;
    unsigned char fixedOrientation;
    std::wstring blendTreeName;
    std::wstring tint;
    std::wstring durationSound;
    float durationSoundVolume;
    float durationSoundPitch;
    std::wstring impactSound;
    float impactSoundVolume;
    float impactSoundPitch;
    std::wstring cessationSound;
    float cessationSoundVolume;
    float cessationSoundPitch;
    WStringArray modelNames;
    FixedArray<float> sizes;
};
}

// FUNCTION: 0x007EAD30
VisualEffectCache::VisualEffectEntry::VisualEffectEntry()
{
    durationSoundVolume = 0.0f;
    unk0C = 0;
    durationSoundPitch = 0.0f;
    pauseAnimate = 0;
    impactSoundVolume = 0.0f;
    crustEffect = 0;
    impactSoundPitch = 0.0f;
    fixedOrientation = 0;
    cessationSoundVolume = 0.0f;
    cessationSoundPitch = 0.0f;
}
