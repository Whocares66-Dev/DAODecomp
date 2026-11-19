// Candidate for 0x007CF730 EC::Cutscene::Actor::GetLookAt.

class LookAt;
class CCCreature;

class CCCreature {
public:
    LookAt* GetLookAt();
};

class LookAt {
public:
    void* LookAt_FromModel(void* model);
};

class LookAtHolder {
public:
    LookAtHolder(LookAt* p) : ptr(p) {}
    ~LookAtHolder() { ptr = 0; }
    LookAt* ptr;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();
    void* GetEntity();
    void* GetLookAt();

    char pad0[0x158];
    LookAt* lookAt;
    char pad1[0x1C0 - 0x15C];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    void* assembledEntity;
};
}
}

void* operator_new(unsigned int size);

// FUNCTION: 0x007CF730
void* EC::Cutscene::Actor::GetLookAt()
{
    if (mappedCreatureId == 0xffffffff && assembledEntity == 0)
    {
        return 0;
    }
    CCCreature* c = (CCCreature*)GetMappedCreature();
    if (c != 0)
    {
        return c->GetLookAt();
    }
    if (lookAt == 0)
    {
        LookAt* p = (LookAt*)operator_new(0x170);
        LookAtHolder h(p);
        if (p != 0)
        {
            void* model = GetEntity();
            h.ptr = (LookAt*)p->LookAt_FromModel(model);
        }
        else
        {
            h.ptr = 0;
        }
        lookAt = h.ptr;
    }
    return lookAt;
}
