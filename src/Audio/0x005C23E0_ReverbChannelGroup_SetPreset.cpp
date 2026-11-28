#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
// Preserve the original temporary cleanup without the STL destructor reset
// stores.
struct Utf8Temporary
{
    char storage[sizeof(ECBase::PoolCharString)];
    __forceinline ECBase::PoolCharString &value()
    {
        return *(ECBase::PoolCharString *)storage;
    }
    __forceinline Utf8Temporary(ECBase::ECString *source) throw()
    {
        new (storage) ECBase::PoolCharString(source->ToNarrow());
    }
    __forceinline ~Utf8Temporary()
    {
        if (value().capacity() >= 16)
            ::operator delete((void *)value().c_str());
    }
};
struct ReverbPresetName : ECBase::ECString
{
    ECBase::ECString &FUN_004C2AB0(const ECBase::ECString &right);
};
extern FMOD::EventSystem *g_fmodEventSystem;
class ReverbChannelGroup
{
  public:
    int pad0[2];
    ReverbPresetName name;
    FMOD_REVERB_PROPERTIES presetA, presetB, presetC;
    float fadeTime198;
    int pad19C;
    int mode1A0;
    bool SetPreset(ECBase::ECString *nameWString, float fadeGate, float unused);
};
// FUNCTION: 0x005C23E0
bool ReverbChannelGroup::SetPreset(ECBase::ECString *nameWString, float fadeGate, float unused)
{
    FMOD::EventSystem *fmod = g_fmodEventSystem;
    if (!fmod)
        return false;
    FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
    if (!nameWString->empty())
    {
        if (*nameWString == L"force_generic")
        {
            FMOD_REVERB_PROPERTIES g = FMOD_PRESET_GENERIC;
            p = g;
        }
        else
        {
            Utf8Temporary holder(nameWString);
            ECBase::PoolCharString &tmp = holder.value();
            fmod->getReverbPreset(tmp.c_str(), &p, 0);
        }
    }
    name.FUN_004C2AB0(*nameWString);
    int m = mode1A0;
    if (m > 0)
    {
        if (m > 3)
            return false;
        fadeTime198 = 1.0f;
        p.Instance = m - 1;
        presetA = p;
        int result;
        if (fadeGate == 0.0f)
        {
            presetB = p;
            presetC = p;
            result = fmod->setReverbProperties(&p);
        }
        else
        {
            presetB = presetC;
            result = 0;
        }
        return result == 0;
    }
    return false;
}
