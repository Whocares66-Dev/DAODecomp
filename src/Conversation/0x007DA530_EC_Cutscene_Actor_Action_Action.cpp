namespace std {
template <class T>
class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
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
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    float ReadFloat(void* field, float* defaultValue);
};
}

namespace EC {
namespace Cutscene {
class Curve;
namespace Actor {
class Action {
public:
    Action(Gff4::StructReader* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    void LoadCurves(void* gffStruct);
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    void* actor;
    bool firstFrame;
    std::vector<Curve*> curves;
};
}
}
}

// FUNCTION: 0x007DA530
EC::Cutscene::Actor::Action::Action(Gff4::StructReader* reader, void* actor)
    : start(0.0f), stop(0.0f), type(0xff), curves(0)
{
    Gff4::StructReader* const sr = *(Gff4::StructReader* volatile*)&reader;
    unsigned char b1 = 0;
    int buf[4];
    void* f = sr->GetTemplateView(buf)->FindFieldById(0x14b4);
    type = sr->ReadByte(f, &b1);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b5);
    start = sr->ReadFloat(f, (float*)&reader);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b6);
    stop = sr->ReadFloat(f, (float*)&reader);
    *(unsigned char*)&reader = 0xff;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b8);
    category = sr->ReadByte(f, (unsigned char*)&reader);
    firstFrame = true;
    LoadCurves(sr);
    this->actor = actor;
}
