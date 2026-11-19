class GFxMovieView;

template <class T>
class GPtr {
public:
    GPtr() : pObject(0) {}
    ~GPtr() {
        if (pObject) {
            void** vt = *(void***)((char*)pObject + 8);
            ((void (__fastcall*)(void*, int))vt[1])(pObject, 0);
        }
    }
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
    ~GuiMovieEntry();
};

// FUNCTION: 0x00528F30
GuiMovieEntry::~GuiMovieEntry()
{
}
