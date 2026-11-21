namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace ECBase {
class ECString {
public:
    ECString() {}
    ECString(unsigned long value, const wchar_t* format, ECString*& result) { result = &FromUnsignedLong(value, format); }
    ~ECString() { ((std::wstring*)this)->~wstring(); }
    ECString& FromUnsignedLong(unsigned long value, const wchar_t* format);
    std::wstring operator+(const wchar_t* rhs);
    int pad[7];
};
}

class LocString;

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
    int unk0, unk4, unk8, unkC;
};
class StructReader {
public:
    TemplateView GetTemplateView();
    LocString GetLocalisedString(unsigned int fieldId, const LocString& defaultValue);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class LocString {
public:
    LocString();
    unsigned char b0;
    int i4;
    std::wstring s8;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
};

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static FacialAnimationManager* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void LoadAnimSet(void* set);
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
class Action {
public:
    Action(Gff4::StructReader* reader, Actor* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual bool WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    Actor* actor;
    bool firstFrame;
    char pad0[0x28 - 0x15];
};

class ActionAnimateFace : public Action {
public:
    ActionAnimateFace(Gff4::StructReader* gffStruct, Actor* actor);
    virtual ~ActionAnimateFace();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void vf18();
    std::wstring wsA;
    std::wstring wsB;
    unsigned char field_0x60;
    int field_0x64;
    LocString loc68;
};
};
}
}

// FUNCTION: 0x007DD1B0
EC::Cutscene::Actor::ActionAnimateFace::ActionAnimateFace(Gff4::StructReader* gffStruct, EC::Cutscene::Actor* actor)
    : Action(gffStruct, actor)
{

    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    loc68 = reader->GetLocalisedString(0x16, LocString());
    { ECBase::ECString* formatted; ECBase::ECString text(loc68.i4, 0, formatted); wsB = formatted->operator+(L"_m"); }
    field_0x60 = 0;
    field_0x64 = 0;
    int view;
    void* field = reader->GetTemplateView().FindFieldById(0x15bc);
    if (field != 0) {
        *(unsigned char*)&actor = 0;
        field = reader->GetTemplateView().FindFieldById(0x15bc);
        unsigned char b = reader->ReadByte(field, (unsigned char*)&actor);
        field_0x64 = b;
    }
    wsA = wsB;
    if (((int*)this)[0x3c / 4] != 0 && ((int*)this)[0x58 / 4] != 0) {
        FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
        m->LoadAnimSet(&wsA);
    }
    stop = 1e+10f;
}





