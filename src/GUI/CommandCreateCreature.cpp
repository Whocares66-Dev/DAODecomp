#include "../../include/GUI/GUIPaperdoll/CommandCreateCreature.h"

class LodManager {
public:
    void Update(float deltaTime);
};

extern LodManager g_lodManager;

using GUI::GUIPaperdoll;
typedef GUI::GUIPaperdoll::CommandCreateCreature CommandCreateCreature;

namespace Graphics {
class IBaseObject;
}

namespace std {
class wstring {
        public: wstring();
        ~wstring();
        wstring& operator=(const wstring&);
        int pad;
        wchar_t buf[8];
        unsigned size, res;
    }
    ;
}

namespace General {
class SafePointer {
        public: SafePointer& Assign(void*);
    }
    ;
}

class AnimBase {
    public: char p[0x18];
    struct {
        void* a;
        Graphics::IBaseObject* b;
    }
    *unk18;
    char p1[0x120];
    int unk13c;
    char p2[0x68];
    bool unk1a8;
    bool HasAnyLodSlot();
    void* GetClipRootTreeName(int);
    void SetBlendTreePriority(void*,int);
    int GetAnimationTimeById(int);
    bool SetAnimationTimeById(int,float);
}
;

class AnimHolder {
    public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual AnimBase* GetAnim();
}
;

class MovementController {
    public: void SetAppearanceType(unsigned short,int);
}
;

class PortraitSettings {
    public: void CopyFrom(void*);
}
;


class ScriptVariableTable {
    public: void ForScript_SetLocalInt(const void*,int,int,bool);
}
;

class CCObject {
    public:
    virtual void Destroy(int);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void Play(int,float,float,int);
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void Set84(int);
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void Set134(int);
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void Set144(int);
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void SetTag(void*);
    char pad04[0x594];
    SmartData::Attribute portrait;
    Graphics::IBaseObject* GetModelObject();
    void ResetFade();
    bool CreateAnimBase(int);
    void SetUnavailableLevels(unsigned);
    std::wstring* GetNameText();
}
;

class CCCreature: public CCObject {
    public: char pad59C[0x784];
    CCCreature(int,int,int);
    void ForScript_SetSoundSet(void*,bool);
    int LoadAppearance(void*,int,int,int);
    bool UpdatePortrait();
}
;

class GameModeController {
    public: int GetGameMode();
}
;

class CClientExoApp {
    public: char p[0x114];
    GameModeController* gameModeController;
}
;

extern CClientExoApp* g_clientExoApp;

extern int g_paperCreatureTag;

namespace GraphicsStructures {
class Object;
}

namespace GUI {
void CopyEquipmentToPaperCreature(GraphicsStructures::Object*,GraphicsStructures::Object*,CCCreature*);
}

struct __declspec(align(16)) Position {
    float x,y,z;
    Position() : x(0.0),y(0.0),z(0.0) {
    }
}
;

namespace Graphics {
class IBaseObject {
        public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
        virtual void m4();
        virtual void SetPosition(const Position&);
        virtual void m6();
        virtual void SetRotation(void*);
        virtual void m8();
        virtual void m9();
        virtual void m10();
        virtual void m11();
        virtual void m12();
        virtual void m13();
        virtual void m14();
        virtual void m15();
        virtual void m16();
        virtual void m17();
        virtual void m18();
        virtual void m19();
        virtual void m20();
        virtual void m21();
        virtual void m22();
        virtual void m23();
        virtual void m24();
        virtual void m25();
        virtual void m26();
        virtual void m27();
        virtual void m28();
        virtual void m29();
        virtual void m30();
        virtual void m31();
        virtual void m32();
        virtual void m33();
        virtual void m34();
        virtual void m35();
        virtual void m36();
        virtual void m37();
        virtual void m38();
        virtual void SetFlags(int);
    }
    ;
}

template<class T> __forceinline T& field(void* p,int off) {
    return *(T*)((char*)p+off);
}

__forceinline AnimBase* anim(CCCreature* c) {
    return ((AnimHolder*)((char*)c+0x70))->GetAnim();
}

__forceinline Graphics::IBaseObject* model(CCObject* c) {
    Graphics::IBaseObject* p=c->GetModelObject();
    return (Graphics::IBaseObject*)((p ? (char*)p-8 : 0)+8);
}

__forceinline SmartData::Attribute& attr(void* p,int off) {
    return field<SmartData::Attribute>(p,off);
}

__forceinline CCCreature* creature(GUI::GUIPaperdoll* p) {
    return (CCCreature*)p->paperCreature.Get();
}

// From src/GUI/0x007B1680_GUI_GUIPaperdoll_CommandCreateCreature_Finish.cpp
// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (unk04) {
        AnimBase* a = ((AnimHolder*)((char*)unk200 + 0x70))->GetAnim();
        if (a->HasAnyLodSlot()) {
            do {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = ((AnimHolder*)((char*)unk200 + 0x70))->GetAnim();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        unk04 = false;
    }
}

// From src/GUI/0x007B2070_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2070
CommandCreateCreature::CommandCreateCreature(int request, void* source, void* paperdoll, bool flagA, bool flagB)
    : request(request), unk200(0), source((CCCreature*)source), paperdoll((GUIPaperdoll*)paperdoll), flagA(flagA), flagB(flagB)
{
    appearance.CopyFrom(*(void**)((char*)source + 0x7b0));
}

// From src/GUI/0x007B2120_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2120
GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature()
{
    if (unk200) {
        unk200->Destroy(1);
    }
}

// From src/GUI/0x007C0BF0_GUI_GUIPaperdoll_CommandCreateCreature_Execute.cpp
// FUNCTION: 0x007C0BF0
void GUI::GUIPaperdoll::CommandCreateCreature::Execute() {
    CCCreature* currentSource = field<CCCreature*>(paperdoll,0x58);
    if (source != currentSource || request != field<int>(paperdoll,0x2f0)) {
        if (unk04) {
            if (!anim(unk200)->HasAnyLodSlot()) unk04=false;
        }
        if (!unk04) {
            if (unk200) unk200->Destroy(1);
            unk200=0;
        }
        return;
    }
    if (unk04) {
        if(anim(unk200)->HasAnyLodSlot()) return;
        Graphics::IBaseObject* m=model(unk200);
        m->SetFlags(0x2000);
        m->SetPosition(Position());
        m->SetRotation((char*)paperdoll+0x120);
        unk200->ForScript_SetSoundSet((char*)source+0x96c,false);
        anim(unk200)->unk1a8=true;
        void* tree=((AnimHolder*)((char*)unk200+0x70))->GetAnim()->GetClipRootTreeName(1);
        if(tree) anim(unk200)->SetBlendTreePriority(tree,0);
        unk200->Play(1,1.0f,-1.0f,1);
        GUIPaperdoll* oldPaperdoll = paperdoll;
        if(oldPaperdoll->paperCreature.Get()) {
            if(!flagB && anim((CCCreature*)oldPaperdoll->paperCreature.Get())) {
                int id=anim(((CCCreature*)paperdoll->paperCreature.Get()))->unk13c;
                int t=((AnimHolder*)((char*)paperdoll->paperCreature.Get()+0x70))->GetAnim()->GetAnimationTimeById(id);
                unk200->Play(id,1.0f,-1.0f,1);
                anim(unk200)->SetAnimationTimeById(id,(float)(t*0.0010000000474974513));
            }
            GUIPaperdoll* portraitPaperdoll = paperdoll;
            if(field<int>((CCCreature*)portraitPaperdoll->paperCreature.Get(),0x78c)) {
                void* src=(void*)((CCCreature*)portraitPaperdoll->paperCreature.Get())->portrait.Get();
                ((PortraitSettings*)unk200->portrait.Get())->CopyFrom(src);
                unk200->UpdatePortrait();
            }
            paperdoll->RemovePaperCreature();
        }
        paperdoll->paperCreature.Set(unk200);
        field<bool>(paperdoll,0x6c)=true;
        ((CCCreature*)paperdoll->paperCreature.Get())->ResetFade();
        GUIPaperdoll* pd=paperdoll;
        ((CCCreature*)pd->paperCreature.Get())->Set84(field<int>(pd,0x84));
        ((CCCreature*)paperdoll->paperCreature.Get())->Set134(1);
        if(field<int>(paperdoll,0x140)==1) {
            Graphics::IBaseObject* m2=model(((CCCreature*)paperdoll->paperCreature.Get()));
            m2->SetPosition(field<Position>(paperdoll,0x130));
            m2->SetRotation((char*)paperdoll+0x120);
        }
        if(g_clientExoApp->gameModeController->GetGameMode()!=11) paperdoll->UpdateCamera(0);
        else {
            GUIPaperdoll* cameraPaperdoll = paperdoll;
            if(attr(cameraPaperdoll,0x144).Get()==1) cameraPaperdoll->UpdateCamera(1);
        }
        unk200=0;
        unk04=false;
        paperdoll->UpdateCharGenScreenshot();
        AnimBase* a=anim(paperdoll->source);
        AnimBase* b=anim(((CCCreature*)paperdoll->paperCreature.Get()));
        if(a && b) {
            void* px=a->unk18->b;
            GraphicsStructures::Object* x=(GraphicsStructures::Object*)(px?(char*)px-8:0);
            void* py=b->unk18->b;
            GraphicsStructures::Object* y=(GraphicsStructures::Object*)(py?(char*)py-8:0);
            GUI::CopyEquipmentToPaperCreature(x,y,((CCCreature*)paperdoll->paperCreature.Get()));
        }
        else {
            std::wstring name;
            if(unk200) name=*unk200->GetNameText();
        }
    }
    else {
        unk200=new CCCreature(-1,0,1);
        field<MovementController>(unk200,0xa30).SetAppearanceType(appearance.appearanceType,appearance.gender);
        unk200->CreateAnimBase(appearance.GetModelKind(0));
        unk200->SetTag(&g_paperCreatureTag);
        int key[2]={
            0,11
        }
        ;
        field<ScriptVariableTable>(unk200,0x2e0).ForScript_SetLocalInt(key,1,1,true);
        unk200->SetUnavailableLevels(14);
        unk200->Set144(0);
        if(flagA) {
            appearance.morphRef=s_pendingHeadMorph;
            ((General::SafePointer*)&s_pendingHeadMorph)->Assign(0);
        }
        unk200->LoadAppearance(&appearance,1,0,1);
        unk04=true;
    }
}

