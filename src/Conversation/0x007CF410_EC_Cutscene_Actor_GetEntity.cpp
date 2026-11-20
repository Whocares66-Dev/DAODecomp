class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class AnimBase;

namespace EC {
namespace Cutscene {
class Entity {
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
    virtual AnimBase* GetEntityFromSlot60();
};

class Actor {
public:
    AnimBase* GetEntity();
    void* GetMappedCreature();

    char pad0[0x70];
    float travelSlope[4];
    char pad1[0x1C0 - 0x80];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CF410
AnimBase* EC::Cutscene::Actor::GetEntity()
{
    AnimBase* result = 0;
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* m = GetMappedCreature();
            if (m != 0)
                result = ((Entity*)((char*)m + 0x70))->GetEntityFromSlot60();
        }
    }
    else if (assembledEntity != 0) {
        result = assembledEntity;
    }
    return result;
}
