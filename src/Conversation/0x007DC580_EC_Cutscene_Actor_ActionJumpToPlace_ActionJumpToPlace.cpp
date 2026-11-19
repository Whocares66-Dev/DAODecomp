// Candidate for 0x007DC580 EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace.

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
};
}

extern int DAT_00adef14;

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
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    void* actor;
    bool firstFrame;
    void* curvesBegin;
    void* curvesEnd;
    void* curvesCap;
    int pad24;
};

class ActionJumpToPlace : public Action {
public:
    ActionJumpToPlace(void* gffStruct, void* actor);
    virtual ~ActionJumpToPlace();
    virtual void Update(float dt, float tLocal);
    virtual void OnBind();
    std::wstring name28;
    std::wstring name44;
    unsigned char f60;
    char pad61[0xf];
    float f70;
    float f74;
    float f78;
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
};
}
}
}

// FUNCTION: 0x007DC580
EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader* sr = (Gff4::StructReader*)gffStruct;
    this->f70 = 0.0f;
    this->f74 = 0.0f;
    this->f78 = 0.0f;
    this->f80 = 0.0f;
    this->f84 = 0.0f;
    this->f88 = 0.0f;
    this->f8c = 1.0f;
    actor = &DAT_00adef14;
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(buf))->FindFieldById(1);
    ((ECBase::ECString*)&this->name28)->Assign((const wchar_t*)sr->ReadStringPtr(field, &actor));
    actor = &DAT_00adef14;
    field = ((Gff4::TemplateView*)sr->GetTemplateView(buf))->FindFieldById(0x15cc);
    ((ECBase::ECString*)&this->name44)->Assign((const wchar_t*)sr->ReadStringPtr(field, &actor));
    this->f60 = 0;
}
