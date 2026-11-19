namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    char pad0[0x28 - 4];
};

class ActionDrawWeapon : public Action {
public:
    ActionDrawWeapon(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    bool unk28;
    bool unk29;
};
}
}
}

// FUNCTION: 0x007DCE50
EC::Cutscene::Actor::ActionDrawWeapon::ActionDrawWeapon(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    struct View { int v[4]; } view;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    unsigned char def = 0;
    void* f1 = ((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(0x1662);
    unsigned char a = reader->ReadByte(f1, &def);
    unk28 = a != 0;
    def = 0;
    void* f2 = ((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(0x1663);
    unsigned char b = reader->ReadByte(f2, &def);
    unk29 = b != 0;
}
