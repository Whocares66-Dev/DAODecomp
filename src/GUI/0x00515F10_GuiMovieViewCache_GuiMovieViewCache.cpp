namespace std {
struct wstring { int pad[7]; ~wstring(); };
}
void operator_delete(void*);
typedef void (__fastcall *VirtFn2)(void*, int);
struct ViewPtr {
    void* p;
    __forceinline ~ViewPtr() {
        if (p) {
            void** vt = *(void***)((char*)p + 8);
            ((VirtFn2)vt[1])(p, 0);
        }
    }
};
namespace ECBase { class ECString; }
class GFxMovieView;
template<class T> class GPtr;
namespace std {
template<class K, class V> struct map {
    int cmp;
    void** head;
    int size;
    struct iterator { map* owner; void* node; iterator(map* o, void* n) : owner(o), node(n) {} };
    iterator erase(iterator, iterator);
    __forceinline ~map() {


        erase(iterator(this, *head), iterator(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}
class GuiMovieViewCache {
public:
    std::map<ECBase::ECString, GPtr<GFxMovieView> > views;
    std::wstring name;
    ViewPtr view;
    ~GuiMovieViewCache();
};
// FUNCTION: 0x00515F10
GuiMovieViewCache::~GuiMovieViewCache() {}

