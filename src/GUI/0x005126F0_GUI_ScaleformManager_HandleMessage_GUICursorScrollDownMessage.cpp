// Candidate for 0x005126F0 GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage.

class GuiMovie;
#include "ECBase/ECDynArray.h"
// out of line in the exe
template<> bool std::vector<GuiMovie*>::empty() const;
template<> GuiMovie*& ECBase::ECDynArray<GuiMovie*>::Back();

class GuiMovieView;
typedef void (__fastcall *ReleaseFn)(GuiMovieView* self, int zero);

class GuiMovieView {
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
    virtual void HandleEvent(void* ev);
    int pad4;
    ReleaseFn* cb;
};

class MovieViewRef {
public:
    GuiMovieView* pObject;
    GuiMovieView* operator->() const { return pObject; }
    ~MovieViewRef() {
        if (pObject) {
            pObject->cb[1](pObject, 0);
        }
    }
};

struct MouseEvent {
    int type;
    bool flag;
    float x;
    float y;
    float z;
    int a;
    int b;
};

class GuiMovie {
public:
    MovieViewRef GetMovieView();
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x15];
    bool running;
    char pad1[0x80 - 0x16];
    ECBase::ECDynArray<GuiMovie*> hoveredMovies;
    static int* MouseToViewport(int* p);
    bool HandleMessage_GUICursorScrollDownMessage(int message);
};
}

// FUNCTION: 0x005126F0
bool GUI::ScaleformManager::HandleMessage_GUICursorScrollDownMessage(int message) {
    if (running) {
        if (!hoveredMovies.empty()) {
            GuiMovie* movie = hoveredMovies.Back();
            if (movie != 0) {
                int pt[2];
                MouseToViewport(pt);
                if (pt[0] != -1 || pt[1] != -1) {
                    float fx = (float)pt[0];
                    MouseEvent ev;
                    ev.flag = false;
                    ev.type = 4;
                    ev.x = fx;
                    ev.a = 0;
                    ev.y = (float)pt[1];
                    ev.b = 0;
                    ev.z = -3.0f;
                    movie->GetMovieView()->HandleEvent(&ev);
                }
                return true;
            }
        }
    }
    return false;
}
