namespace std {
class wstring {
public:
    wchar_t buf[8];
    int extra;
    int size;
    int res;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
    bool FUN_004C0F10(const wstring& suffix, int n);
    void resize(int n);
};

template<class T>
class vector {
public:
    int pad[4];
    void FUN_0054B380(void* name);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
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
    std::vector<std::wstring> temporaryAnimationTrees;  // 0xca0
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
                temporaryAnimationTrees.FUN_0054B380(name);
            }
        }
        else if (kind == 2)
        {
            clipId = GetPlayingAnimation();
            std::wstring local_2c;
            void* root = animBase->GetClipRootTreeName(clipId);
            if (root != 0)
            {
                local_2c = *(std::wstring*)root;
            }
            animBase->vf37(name, 0xf);
            std::wstring wStack_48(*(std::wstring*)name);
            bool cVar1 = wStack_48.FUN_004C0F10(L".anb", 4);
            if (cVar1)
            {
                wStack_48.resize(wStack_48.size - 4);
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






