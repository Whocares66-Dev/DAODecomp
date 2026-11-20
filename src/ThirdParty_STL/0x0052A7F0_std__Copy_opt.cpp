#include <algorithm>
class GFxMovieView;
template<class T> class GPtr {
public:
    T* pObject;
    GPtr& operator=(const GPtr& other) {
        if (other.pObject) ((void (__fastcall*)(void*))(**(void***)((char*)other.pObject + 8)))(other.pObject);
        if (pObject) ((void (__fastcall*)(void*, int))(*(void***)((char*)pObject + 8))[1])(pObject, 0);
        pObject = other.pObject;
        return *this;
    }
};
class ResourceHandle {
public:
    int data[2];
    ResourceHandle& operator=(const ResourceHandle&);
};
class GuiMovieEntry {
public:
    GPtr<GFxMovieView> first;
    int unk4;
    ResourceHandle handle;
    bool unk10;
};
// FUNCTION: 0x0052A7F0 std::_Copy_opt<GuiMovieEntry*,GuiMovieEntry*>
template GuiMovieEntry* std::_Copy_opt(GuiMovieEntry*, GuiMovieEntry*, GuiMovieEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
