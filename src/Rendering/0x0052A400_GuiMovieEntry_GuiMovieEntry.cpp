class GFxMovieView;

template <class T>
class GPtr {
public:
    GPtr() : pObject(0) {}
    GPtr(const GPtr& o) {
        if (o.pObject) {
            ((void (__fastcall*)(void*))(**(void***)((char*)o.pObject + 8)))(o.pObject);
        }
        pObject = o.pObject;
    }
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
    GuiMovieEntry(const GuiMovieEntry& other);
};

// FUNCTION: 0x0052A400
GuiMovieEntry::GuiMovieEntry(const GuiMovieEntry& other)
    : first(other.first), unk4(other.unk4), safePtr((int*)&other.safePtr)
{
}
