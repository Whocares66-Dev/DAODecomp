#include "AnimBase.h"

class AnimModel {
public:
    virtual ~AnimModel();
    virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(unsigned bits);
};

class AnimModelLods {
public:
    int unk0;
    AnimModel* currentModel;
    AnimModel* GetCurrent() { return currentModel; }
};

class GdaTables {
public:
    static void* GetAnimName(int clipId, bool* found);
};

// From src/Animation/0x00A5D720_AnimBase_ClearModelFlags.cpp
// FUNCTION: 0x00A5D720
void AnimBase::ClearModelFlags(unsigned bits)
{
    modelLods->GetCurrent()->V28(bits);
}

// From src/Animation/0x00A5F440_AnimBase_GetClipRootTreeName.cpp
// FUNCTION: 0x00A5F440
void* AnimBase::GetClipRootTreeName(int clipId)
{
    void* result = 0;
    bool found = false;
    void* name = GdaTables::GetAnimName(clipId, &found);
    if (found) {
        result = FindTreeNameForClip((const ECBase::ECString *)(name));
    }
    return result;
}
