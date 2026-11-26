// Candidate for 0x007CDF30 EC::Cutscene::Actor::AddAnimation. Check: python tools/daocheck.py <this file>

#include "AnimBase.h"
#include "CCCreature.h"
#include "SEffectsHolder.h"

// out of line in the exe (0x004C3F90, the pool string's resize)
namespace std {
template<> void basic_string<wchar_t, char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type);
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
    virtual void Play(ECBase::ECString* tree, ECBase::ECString* clip, float speed, float time);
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



class Actor {
public:
    void AddAnimation(ECBase::ECString* treeName, ECBase::ECString* clipName, float time);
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

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007CDF30
void EC::Cutscene::Actor::AddAnimation(ECBase::ECString* treeName, ECBase::ECString* clipName, float time)
{
    if (!clipName->empty()) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                void* mapped = GetMappedCreature();
                if (mapped != 0) {
                    static_cast<SEffectsHolder*>((CCCreature*)mapped)->GetAnimation()->SetCurrentAnimationByName(clipName, 0.0f, -1.0f, time, treeName, false);
                }
            }
        } else {
            if (model != 0) {
                char cVar1;
                ECBase::ECString local_2c(*treeName);
                {
                    cVar1 = local_2c.EndsWithNoCase(L".anb", 4);
                }
                if (cVar1 != 0)
                    local_2c.resize(local_2c.size() - 4);
                AnimNode* node = ((ModelBase*)model)->GetNode();
                node->Play(&local_2c, clipName, 0.0f, time);
            } else {
                if (assembledEntity != 0)
                    assembledEntity->PlayAnimationByName(clipName, treeName, 0.0f, time, 1.0f, -1.0f);
            }
        }
    }
}



