class GFxMovieView;

template <class T>
class GPtr {
public:
    GPtr() : pObject(0) {}
    ~GPtr();
    T* pObject;
};

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    SynchSafePointer(T* object);
    ~SynchSafePointer();
};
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
