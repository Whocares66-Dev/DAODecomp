#pragma optimize("", off)
#pragma push_macro("__forceinline")
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"
#include <vector>
#pragma pop_macro("__forceinline")
#pragma optimize("", on)



#pragma strict_gs_check(on)
class AnimationTreeName : public ECBase::ECString {
public:
    __forceinline AnimationTreeName() {}
    __forceinline AnimationTreeName(const ECBase::ECString& source) : ECBase::ECString(source) {}
    bool FUN_004C0F10(const ECBase::ECString& suffix, int n);
};

class RootTreeName : public ECBase::ECString {
public:
    // Out-of-line game string copy-assignment entry point.
    ECBase::ECString& FUN_004C2AB0(const ECBase::ECString&);
};

namespace ECResMan {
class TypeList : public std::vector<ECBase::ECString> {
public:
    unsigned int AddUnique(void* type);
};
}

class AnimBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35(void* name, int n);
    virtual void vf36();
    virtual void vf37(void* name, int n);
    void* GetClipRootTreeName(int clipId);
    void SetBlendTreePriority(void* treeName, int position);
};

class LookAt {
public:
    void StartPartClips();
};

class CCObject { public: virtual void base0(); int GetPlayingAnimation(); unsigned char IsAnimationLooping(int); };
class CCCreature : public CCObject {
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);

    LookAt* GetLookAt();
    void ApplyAnimationTree(int kind, void* name, char flag);

    int pad0[(0x154 - 4) / 4];
    AnimBase* animBase;          // 0x154
    int pad1[(0xca0 - 0x158) / 4];
    ECResMan::TypeList temporaryAnimationTrees;  // 0xca0
};

// FUNCTION: 0x006B5B30
void CCCreature::ApplyAnimationTree(int kind, void* name, char flag)
{
    int clipId;
    if (*((int*)name + 5) != 0)
    {
        if (kind == 0 || kind == 1)
        {
            animBase->vf35(name, 0xf);
            if (kind == 1)
            {
                animBase->SetBlendTreePriority(name, 0);
            }
            if (flag != 0)
            {
                temporaryAnimationTrees.AddUnique(name);
            }
        }
        else if (kind == 2)
        {
            clipId = GetPlayingAnimation();
            RootTreeName localStorage;
            ECBase::ECString& local_2c = localStorage;
            void* root = animBase->GetClipRootTreeName(clipId);
            if (root != 0)
            {
                localStorage.FUN_004C2AB0(*(ECBase::ECString*)root);
            }
            animBase->vf37(name, 0xf);
            AnimationTreeName stackStorage(*(ECBase::ECString*)name);
            ECBase::ECString& wStack_48 = stackStorage;
            bool cVar1 = stackStorage.FUN_004C0F10(L".anb", 4);
            if (cVar1)
            {
                wStack_48.resize(wStack_48.size() - 4);
            }
            bool bVar2 = *(ECBase::ECString*)&local_2c == *(ECBase::ECString*)&wStack_48;
            if (bVar2)
            {
                if (IsAnimationLooping(clipId)) Play(clipId, 1.0f, -2.0f, 1);
                else Play(1, 1.0f, -2.0f, 1);
            }
        }
        GetLookAt()->StartPartClips();
    }
}






