#include <windows.h>

extern int DAT_00adef14;
extern float DAT_00adef18;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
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
    TemplateView* GetTemplateView(void* out);
    wchar_t* ReadStringPtr(void* field, void* defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

struct Tmp {
    int d[4];
    ~Tmp() {}
};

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
    int pad4[9];
};

class ActionJumpToCamera : public Action {
public:
    ActionJumpToCamera(void* reader, void* actor);
    virtual ~ActionJumpToCamera();
    virtual void Update(float dt, float tLocal);
    std::wstring name;
    unsigned char f44;
    bool f45;
    unsigned char f46;
    char pad47[9];
    float f50;
    float f54;
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
};
}
}
}

// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void* reader, void* actor)
    : EC::Cutscene::Actor::Action(reader, actor)
{
    f50 = 0.0f;
    f54 = 0.0f;
    f58 = 0.0f;
    f60 = 0.0f;
    f64 = 0.0f;
    f68 = 0.0f;
    f6c = 1.0f;
    actor = &DAT_00adef14;
    Gff4::StructReader* r = (Gff4::StructReader*)reader;
    Tmp buf;
    void* fld = r->GetTemplateView(buf.d)->FindFieldById(1);
    wchar_t* s = r->ReadStringPtr(fld, &actor);
    ((ECBase::ECString*)&name)->Assign(s);
    *(unsigned char*)&actor = 0;
    fld = r->GetTemplateView(buf.d)->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char*)&actor);
    f44 = b != 0;
    *(unsigned char*)&actor = 0;
    fld = r->GetTemplateView(buf.d)->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char*)&actor);
    f45 = b != 0;
    f70 = 60.0f;
    f46 = 0;

}
