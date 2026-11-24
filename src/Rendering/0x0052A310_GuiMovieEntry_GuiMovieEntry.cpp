#include "Multithreading/SynchSafePointer.h"
class GFxMovieView;

template <class T>
class GPtr {
public:
    GPtr() : pObject(0) {}
    ~GPtr();
    T* pObject;
};

namespace Multithreading {
}

class GuiMovieEntry {
public:
    GPtr<GFxMovieView> first;
    int unk4;
    Multithreading::SynchSafePointer<int> safePtr;
    GuiMovieEntry();
};

// FUNCTION: 0x0052A310
GuiMovieEntry::GuiMovieEntry()
    : unk4(-1), safePtr(0)
{
}
