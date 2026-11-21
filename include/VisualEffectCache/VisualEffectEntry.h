#pragma once

#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];

};
}

class Stub {
public:
    void ZeroDwords_4_8();

};

class WStringArray {
public:
    WStringArray(unsigned int count = 0);
    ~WStringArray();
    void Resize(unsigned int count);
    std::wstring* items;
    unsigned int count;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Resize(unsigned int count);
};
}

template<class T> class FixedArray : public ECBase::ECDynArray<T> {
public:
    FixedArray(unsigned int count = 0);
    ~FixedArray();
    T* data;
    unsigned int count;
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
    virtual ~VisualEffectEntry();  // slot 0, 0x007EAF40
    virtual void Load();  // override slot 1, matched, 0x007E9E00
    VisualEffectEntry();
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

