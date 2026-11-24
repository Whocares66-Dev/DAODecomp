#include <windows.h>
#include "ECBase/ECString.h"



namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    int unk0;
    int unk4;
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer& other);
    void MakeWeak();
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class GuiMovie {
public:
    Multithreading::SynchSafePointer<int> BindRenderTargetImage(const ECBase::ECString& imageName, int width, int height);
};

namespace GUI {
// keeps its own GUIPaperdoll: C3861 'SetTextureHandle': identifier not found
class GUIPaperdoll {
public:
    char pad0[0x2d4];
    int field_0x2D4;
    int field_0x2D8;
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr);
    void BindToMovie(void* movie);
};
}

// FUNCTION: 0x007BC600
void GUI::GUIPaperdoll::BindToMovie(void* movie)
{
    if (movie == 0) {
        SetTextureHandle(Multithreading::SynchSafePointer<int>(movie));
        return;
    }
    SetTextureHandle(((GuiMovie*)movie)->BindRenderTargetImage(L"paperdoll", field_0x2D4, field_0x2D8));
}
