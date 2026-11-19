namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
    unsigned char ReadByte(void* field, unsigned char* out);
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
private:
    char pad0[0x28 - 0x04];
};

class ActionLinkToActor : public Action {
public:
    ActionLinkToActor(void* gffStruct, void* actor);
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void* actorList);
    void Unlink();
private:
    int actorId;           // +0x28
    std::wstring name;     // +0x2c
    bool flag48;           // +0x48
    bool flag49;           // +0x49
    int field4C;           // +0x4c
};

// FUNCTION: 0x007DB900
ActionLinkToActor::ActionLinkToActor(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    actor = 0;
    void* field = reader->GetTemplateView(buf)->FindFieldById(0x15fe);
    actorId = reader->ReadDword(field, (unsigned int*)&actor);
    actor = 0;
    field = reader->GetTemplateView(buf)->FindFieldById(0x15ff);
    field4C = reader->ReadDword(field, (unsigned int*)&actor);
    *(unsigned char*)&actor = 0;
    field = reader->GetTemplateView(buf)->FindFieldById(0x1604);
    flag49 = reader->ReadByte(field, (unsigned char*)&actor) != 0;
    *(unsigned char*)&actor = 0;
    field = reader->GetTemplateView(buf)->FindFieldById(0x1605);
    flag48 = reader->ReadByte(field, (unsigned char*)&actor) != 0;
}

}
}
}
