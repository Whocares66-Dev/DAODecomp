namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    bool empty();
    T& back();
    int pad[4];
};
}

class GuiMovie;

class SubObj194 {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual void vf54(int v);
    char pad[0x9c];
};

class Input {
public:
    static Input* Get();
    int* AxisPair(int* out, int* key);
};

struct MouseEvent;
class GFxMovieView;

struct RefOps {
    void* slot0;
    void (__fastcall *slot1)(GFxMovieView*, void*);
};

class GFxMovieView {
public:
    virtual void* unk00();
    virtual void* unk04();
    virtual void* unk08();
    virtual void* unk0C();
    virtual void* unk10();
    virtual void* unk14();
    virtual void* unk18();
    virtual void* unk1C();
    virtual void* unk20();
    virtual void* unk24();
    virtual void* unk28();
    virtual void* unk2C();
    virtual void* unk30();
    virtual void* unk34();
    virtual void* unk38();
    virtual void* unk3C();
    virtual void* unk40();
    virtual void* unk44();
    virtual void* unk48();
    virtual void* unk4C();
    virtual void* unk50();
    virtual void* unk54();
    virtual void* unk58();
    virtual void* unk5C();
    virtual void* unk60();
    virtual void* unk64();
    virtual void* unk68();
    virtual void* unk6C();
    virtual void* unk70();
    virtual void* unk74();
    virtual void* unk78();
    virtual void* unk7C();
    virtual void* unk80();
    virtual void* unk84();
    virtual void* unk88();
    virtual void* unk8C();
    virtual void* unk90();
    virtual void* unk94();
    virtual void HandleEvent(MouseEvent* ev);
    int pad04;
    RefOps* ops08;
};

struct Ptr {
    GFxMovieView* p;
    ~Ptr() {
        if (p) {
            p->ops08->slot1(p, 0);
        }
    }
};

class GuiMovie {
public:
    Ptr GetMovieView();
    void SendMouseMove(int* ev, int down);
    void Step(float dt, float dt2, bool gated);
    void Invoke(const char* method, void* a, void* b, int c);
};

struct MouseEvent {
    int type;
    unsigned char flag;
    float x;
    float y;
    float z;
    int a;
    int b;
};

struct Variant {
    int type;
    int pad;
    double value;
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x80];
    std::vector<GuiMovie*> movies;
    GuiMovie* FindMovie(const std::wstring& name);
    void StartDragging(void* movie);
};

class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    char pad0[0x120 - 4];
    ScaleformManager* scaleformManager;
    char pad1[0x194 - 0x124];
    SubObj194 sub194;
    GuiMovie* tooltipMovie;

    bool HandleMessage_StartDraggingMessage(void* message);
};
}

// FUNCTION: 0x0060F3D0
bool GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage(void* message)
{
    Variant args[2];
    sub194.vf54(1);
    std::vector<GuiMovie*>& movies = scaleformManager->movies;
    tooltipMovie = movies.empty() ? 0 : movies.back();

    GuiMovie* movie;
    {
        std::wstring name(L"Tooltips");
        movie = scaleformManager->FindMovie(name);
    }
    if (movie != 0) {
        int out[2];
        { int key = 0x2b;
        Input::Get()->AxisPair(out, &key); }
        MouseEvent ev;
        float fx = (float)out[0];
        ev.flag = 0;
        ev.x = fx;
        ev.type = 2;
        ev.y = (float)out[1];
        ev.z = 0.0f;
        ev.a = 0;
        ev.b = 0;
        {
            movie->GetMovieView().p->HandleEvent(&ev);
        }
        movie->SendMouseMove(out, 1);
        movie->Step(0.0f, 0.0f, false);
        args[0].type = 3;
        args[0].value = ((float*)message)[1];
        args[1].type = 3;
        args[1].value = ((float*)message)[2];
        movie->Invoke("Tooltips.StartDragging", 0, args, 2);
    }
    {
        std::wstring name2(L"Tooltips");
        GuiMovie* m2 = scaleformManager->FindMovie(name2);
        scaleformManager->StartDragging(m2);
    }
    return true;
}

