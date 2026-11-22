#include "SavePresetMessage.h"  // verified class header (tools/adopt.py)
struct PartyTacticEntry;

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline int size() const { if (!first) return 0; return last - first; }
    __forceinline T& operator[](unsigned i) { if (i >= (unsigned)size()) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void NotifyObservers();
    int unk4;
    int unk8;
    T value;
    T* GetAddress_0xC();
};
}

class PartyTactics {
public:
    int pad0[0x6c / 4];
    SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*> > tacticsList;
    int pad1[(0xa4 - 0x88) / 4];
    ECBase::ECDynArray<ECBase::ECDynArray<PartyTacticEntry*> > customPresets;
    int pad2[(0xc4 - 0xb4) / 4];
    SmartData::Attribute<int> presetIndex;
    SmartData::Attribute<int> presetType;
    SmartData::Attribute<bool> dirty;

    static void CopyEntryValues(ECBase::ECDynArray<PartyTacticEntry*>* src, ECBase::ECDynArray<PartyTacticEntry*>* dst);
    bool HandleMessage_SavePresetMessage(void* message);
};

// FUNCTION: 0x007AE780
bool PartyTactics::HandleMessage_SavePresetMessage(void* message)
{
    ECBase::ECDynArray<PartyTacticEntry*>* src;
    SavePresetMessage* m = (SavePresetMessage*)message;
    int index = m->field4;
    if (index >= 0) {
        if (index < (int)customPresets.size()) {
            src = &customPresets[index];
            CopyEntryValues(src, tacticsList.GetAddress_0xC());
            int* pi = (int*)presetIndex.GetAddress_0xC();
            *pi = m->field4;
            int* pt = (int*)presetType.GetAddress_0xC();
            *pt = 1;
            unsigned char* pd = (unsigned char*)dirty.GetAddress_0xC();
            *pd = 0;
            dirty.NotifyObservers();
            presetType.NotifyObservers();
            presetIndex.NotifyObservers();
        }
    }
    return true;
}

