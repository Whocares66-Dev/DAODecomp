#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

class StringList {
public:
    bool Contains(void* str);
};

class AnimModelPlayer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetAnimationTime(void* tree, void* clip, float t, int flag);
};

class AnimModelSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual AnimModelPlayer* GetPlayer();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModelSource* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x64 - 0x1C];
    StringList treeNames;
    char pad2[0xF4 - 0x65];
    Multithreading::Mutex mutex;

    void* FindTreeNameForClip(void* clipName);
    bool SetAnimationTime(void* clip, float t, void* tree, int flag);
};

// FUNCTION: 0x00A5F100
bool AnimBase::SetAnimationTime(void* clip, float t, void* tree, int flag)
{
    bool result = false;
    AnimModelSource* src = modelLods->currentModel;
    if (src != 0) {
        AnimModelPlayer* player = src->GetPlayer();
        if (player != 0) {
            Multithreading::ScopedLock lock(&mutex, true);
            void* tr = tree;
            if (tr == 0 || !treeNames.Contains(tr)) {
                tr = FindTreeNameForClip(clip);
            }
            if (tr != 0) {
                result = player->SetAnimationTime(tr, clip, t, flag);
            }
        }
    }
    return result;
}
