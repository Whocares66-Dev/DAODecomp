// Candidate for 0x007CDF30 EC::Cutscene::Actor::AddAnimation. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    char FUN_004C0F10(const wstring& other, int mode);
    void FUN_004C3F90(int pos);
    wchar_t buf[8];
    int pad2[3];
};
}

namespace EC {
namespace Cutscene {

class AnimNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Play(std::wstring* tree, std::wstring* clip, float speed, float time);
};

class ModelBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual AnimNode* GetNode();
};

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void PlayAnimationByName(void* clip, void* tree, float a, float b, float c, float d);
    void SetCurrentAnimationByName(void* name, float speed, float blend, float startOffset, void* treeName, bool startRootMotion);
};

class CreatureSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnim();
};

class Actor {
public:
    void AddAnimation(std::wstring* treeName, std::wstring* clipName, float time);
    void* GetMappedCreature();

    int pad0[0x154 / 4];
    void* model;
    int pad1[(0x1C0 - 0x158) / 4];
    unsigned int mappedCreatureId;
    int pad2[(0x1E0 - 0x1C4) / 4];
    AnimBase* assembledEntity;
};

}
}

extern void* g_clientExoApp;

// FUNCTION: 0x007CDF30
void EC::Cutscene::Actor::AddAnimation(std::wstring* treeName, std::wstring* clipName, float time)
{
    if (clipName->pad2[1] != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                void* mapped = GetMappedCreature();
                if (mapped != 0) {
                    ((CreatureSub*)((char*)mapped + 0x70))->GetAnim()->SetCurrentAnimationByName(clipName, 0.0f, -1.0f, time, treeName, false);
                }
            }
        } else {
            if (model != 0) {
                char cVar1;
                std::wstring local_2c(*treeName);
                {
                    cVar1 = local_2c.FUN_004C0F10(L".anb", 4);
                }
                if (cVar1 != 0)
                    local_2c.FUN_004C3F90(local_2c.pad2[1] - 4);
                AnimNode* node = ((ModelBase*)model)->GetNode();
                node->Play(&local_2c, clipName, 0.0f, time);
            } else {
                if (assembledEntity != 0)
                    assembledEntity->PlayAnimationByName(clipName, treeName, 0.0f, time, 1.0f, -1.0f);
            }
        }
    }
}



