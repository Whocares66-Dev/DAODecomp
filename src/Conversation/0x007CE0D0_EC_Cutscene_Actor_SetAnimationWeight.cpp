namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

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
    virtual void vf48(void* a, void* b, float w, float c);
    virtual AnimBase* vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void SetWeight(void* clip, float weight, float c, void* tree);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetAnimationWeight(std::wstring* treeName, std::wstring* clipName, float weight);
    void* GetMappedCreature();

    char pad0[0x154];
    void* model;
    char pad1[0x1C0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE0D0
void EC::Cutscene::Actor::SetAnimationWeight(std::wstring* treeName, std::wstring* clipName, float weight)
{
    if (clipName->pad[5] != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                void* mc = GetMappedCreature();
                if (mc != 0) {
                    AnimBase* p = ((AnimBase*)((char*)mc + 0x70))->vf60();
                    p->SetWeight(clipName, weight, -1.0f, treeName);
                    return;
                }
            }
        } else if (model != 0) {
            if ((unsigned int)treeName->pad[5] > 4) {
                AnimBase* p = ((AnimBase*)model)->vf4c();
                p->vf48(treeName, clipName, weight, -1.0f);
            }
        } else if (assembledEntity != 0) {
            assembledEntity->SetWeight(clipName, weight, -1.0f, treeName);
            return;
        }
    }
}
