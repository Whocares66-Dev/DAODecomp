// Candidate for 0x005125E0 GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage. Check: python tools/daocheck.py <this file>

class GuiMovie;
#include "ECBase/ECDynArray.h"
// out of line in the exe
template<> bool std::vector<GuiMovie*>::empty() const;
template<> GuiMovie*& ECBase::ECDynArray<GuiMovie*>::Back();

class GuiMovie;

struct GFxEvent {
    int type;
    bool flag;
    float x;
    float y;
    float z;
    int a;
    int b;
};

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
    virtual void HandleEvent(GFxEvent* ev);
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
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;
    bool HandleMessage_GUICursorScrollUpMessage(int message);
    static int* MouseToViewport(int* p);
};
}

// FUNCTION: 0x005125E0
bool GUI::ScaleformManager::HandleMessage_GUICursorScrollUpMessage(int message) {
    if (running) {
        if (!hoveredMovies.empty()) {
            GuiMovie* movie = hoveredMovies.Back();
            if (movie != 0) {
                int p[2];
                MouseToViewport(p);
                if (p[0] != -1 || p[1] != -1) {
                    float fx = (float)p[0];
                    GFxEvent ev;
                    ev.flag = false;
                    ev.x = fx;
                    ev.type = 4;
                    ev.a = 0;
                    ev.y = (float)p[1];
                    ev.b = 0;
                    ev.z = 3.0f;
                    movie->GetMovieView().p->HandleEvent(&ev);
                }
                return true;
            }
        }
    }
    return false;
}
