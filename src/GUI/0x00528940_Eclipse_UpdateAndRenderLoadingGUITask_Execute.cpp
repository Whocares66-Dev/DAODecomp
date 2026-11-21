namespace Multithreading {
void __cdecl Sleep(unsigned int ms);

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

class GRenderer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

namespace Graphics {
class GraphicsDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Present();
    virtual void Clear(int flags);
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual GraphicsDriver* Slot63();
};

void* __cdecl GetCurrentDriver();
}

namespace Eclipse {

class IGraphicsInternal {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual GRenderer* GetGRenderer();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual bool GetByte_0x16C();
    void DrawGuiMovies();
};

}

class IGUISystem {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Update(float a, float b, int c);
};

class CClientExoApp {
public:
    int pad0[0x158 / 4];
    IGUISystem* guiSystem;
};

extern Eclipse::IGraphicsInternal* g_graphics;
extern CClientExoApp* g_clientExoApp;

namespace Eclipse {
class UpdateAndRenderLoadingGUITask : public Multithreading::Task {
public:
    virtual ~UpdateAndRenderLoadingGUITask();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    static const float kStep;
private:
    int pad0[5];
    bool unk18;
};
}

// FUNCTION: 0x00528940
int Eclipse::UpdateAndRenderLoadingGUITask::Execute(float unused)
{
    Multithreading::Sleep(0x42);
    if (g_graphics->GetByte_0x16C()) {
        if (g_clientExoApp != 0) {
            IGUISystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) gs->Update(0.06599999964237213f, 0.06599999964237213f, 1);
        }
        Eclipse::IGraphicsInternal* gfx = g_graphics;
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        Graphics::GraphicsDriver* s = drv->Slot63();
        s->Clear(1);
        s->BeginScene();
        if (gfx->GetGRenderer() != 0) {
            gfx->GetGRenderer()->Slot3();
        }
        gfx->DrawGuiMovies();
        s->EndScene();
        if (s->Present()) {
            if (g_graphics->GetByte_0x16C()) {
                return 2;
            }
        }
    }
    this->unk18 = true;
    return 3;
}

