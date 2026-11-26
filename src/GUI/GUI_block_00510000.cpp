#include "GuiCommands.h"  // verified class header (tools/adopt.py)
#include <windows.h>

class FSCommandSource {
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
    virtual void* unk98();
    virtual void* unk9C();
    virtual void* unkA0();
    virtual void* unkA4();
    virtual void* unkA8();
    virtual void* GetFSCommandId();
};



namespace GUI {
class ScaleformManager {
public:
    int pad0[0xa8 / 4];
    GuiCommands commands;
    void DispatchFSCommand(FSCommandSource* source, char* name, int arg);
};
}

namespace Stub {
void NoOp(int x) throw();
}

namespace GUI {
class GUIManager {
public:
    GUIManager();
    static GUIManager* Get();
    static GUIManager* s_instance;
    int pad[0x58 / 4];
};
}

class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void* self);
    void AddRef() { (**cb)(this); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
};

class GuiMovie {
public:
    int pad0[0x1c / 4];
    MovieView* movieView;
    Ptr GetMovieView();
};

struct Obj {
    virtual void S0();
    virtual void S1();
    virtual unsigned GetFlags();
    virtual void Apply(unsigned v);
    int pad[2];
    Obj* child;
};

struct GraphicsManager {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
    virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
    virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
    virtual void S48(); virtual void S49();
    virtual unsigned Slot50();
};

extern GraphicsManager* g_graphics;

class EclipseGFxImageInitializationVisitor {
public:
    void Visit(int unused, Obj* node, int c, int d);
};

class GRefCountBase {
public:
    virtual ~GRefCountBase();
    LONG refCount;
    void Release() {
        if (InterlockedExchangeAdd(&refCount, -1) - 1 == 0) {
            delete this;
        }
    }
};

template<class T> class GPtr {
public:
    ~GPtr();
    T* pObject;
};

// From src/GUI/0x00510980_GUI_ScaleformManager_DispatchFSCommand.cpp
// FUNCTION: 0x00510980
void GUI::ScaleformManager::DispatchFSCommand(FSCommandSource* source, char* name, int arg) {
    void* id = source->GetFSCommandId();
    commands.DispatchFSCommand(id, name, arg);
}

// From src/GUI/0x00510CA0_GUI_GUIManager_Get.cpp
// FUNCTION: 0x00510CA0
GUI::GUIManager* GUI::GUIManager::Get()
{
    if (s_instance == 0) {
        Stub::NoOp(2);
        GUIManager* p = new GUIManager();
        s_instance = p;
        Stub::NoOp(2);
    }
    return s_instance;
}

// From src/GUI/0x00510FA0_GuiMovie_GetMovieView.cpp
// FUNCTION: 0x00510FA0
Ptr GuiMovie::GetMovieView() {
    Ptr r;
    MovieView* volatile dead = 0;
    if (movieView) movieView->AddRef();
    r.p = movieView;
    return Ptr(r);
}

// From src/GUI/0x005110B0_EclipseGFxImageInitializationVisitor_Visit.cpp
// FUNCTION: 0x005110B0
void EclipseGFxImageInitializationVisitor::Visit(int unused, Obj* node, int c, int d)
{
    unsigned r = node->GetFlags();
    if ((r & 0xff00) == 0x100) {
        node = node->child;
        node->Apply(g_graphics->Slot50());
    }
}

// From src/GUI/0x005117E0_GPtr_GPtr.cpp
// FUNCTION: 0x005117E0
GPtr<GRefCountBase>::~GPtr() {
    if (pObject) {
        pObject->Release();
    }
}
