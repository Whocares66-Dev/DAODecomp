#include <intrin.h>
namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8, unkC, unk10, unk14;
    unsigned capacity18;
    bool operator==(const ECString& other);
};
}
class GuiMovie { public: ECBase::ECString name; };
void __cdecl _invalid_parameter_noinfo();
template<class T> class DefaultSet;
template<class T> struct SetCursor {
    DefaultSet<T>* volatile owner;
    int* volatile node;
    bool ok;
    __forceinline SetCursor() { owner = 0; node = 0; ok = false; }
    __forceinline T const& operator*();
};
template<class T> class DefaultSet {
public:
    int unk0;
    int* head;
    int size;
    T* defaultValue;
    __forceinline T const& Current(SetCursor<T>& it) const { if (it.ok) return *it; return *defaultValue; }
    T const& Begin(SetCursor<T>* out);
    T const& Next(SetCursor<T>* out);
};
template<class T> __forceinline T const& SetCursor<T>::operator*() {
    DefaultSet<T>* container = owner;
    if (!container) _invalid_parameter_noinfo();
    int* current = node;
    if (current == container->head) _invalid_parameter_noinfo();
    return *(T*)(current + 3);
}
namespace GUI {
class ScaleformManager {
public:
    int pad0[0x70/4];
    DefaultSet<GuiMovie*> movies;
    GuiMovie* FindMovie(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00511730
GuiMovie* GUI::ScaleformManager::FindMovie(const ECBase::ECString& name) {
    SetCursor<GuiMovie*> it;
    movies.Begin(&it);
    while (it.ok) {
        GuiMovie* movie = movies.Current(it);
        if (movie->name == name) return movie;
        movies.Next(&it);
    }
    return 0;
}
