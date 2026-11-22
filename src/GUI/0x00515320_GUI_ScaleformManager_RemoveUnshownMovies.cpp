void __cdecl _invalid_parameter_noinfo();
class GuiMovie;
class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void*);
};
struct Ptr {
    MovieView* p;
    ~Ptr() { if(p) { void** vt=*(void***)((char*)p+8); ((void (__fastcall*)(void*,int))vt[1])(p,0); } }
};
struct ViewRef {
    MovieView* p;
    __forceinline ViewRef(GuiMovie* const& movie);
    ViewRef(const ViewRef& o) { if(o.p) (**o.p->cb)(o.p); p=o.p; }
    ~ViewRef() { if(p) { void** vt=*(void***)((char*)p+8); ((void (__fastcall*)(void*,int))vt[1])(p,0); } }
};
struct PairIB { void* first; void* second; bool flag; };
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first; T* last; T* end;
    vector(unsigned n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const { return first==0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if(!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
    T* GetAt(unsigned i) { if(i<size()) return &(*this)[i]; return &s_default; }
    static T s_default;
};
template<class T> class set {
public:
    PairIB FUN_00824B30(PairIB* p);
};
}
class GuiMovie {
public:
    void Step(float,float,bool);
    void Reset();
    Ptr GetMovieView();
    ~GuiMovie();
};
class GuiMovieSet {
public:
    int unk0[4];
    PairIB* Find(PairIB* out, ViewRef view);
};
__forceinline ViewRef::ViewRef(GuiMovie* const& movie) {
    Ptr temp = movie->GetMovieView();
    if(temp.p) (**temp.p->cb)(temp.p);
    p=temp.p;
}
class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};
namespace GUI {
class ScaleformManager {
public:
    int pad0[0x70/4];
    GuiMovieSet movies;
    std::vector<GuiMovie*> hoveredMovies;
    std::vector<GuiMovie*> draggedMovies;
    GuiMovie* pressedMovie;
    void CollectUnshownMovies(std::vector<GuiMovie*>* out);
    void RemoveUnshownMovies();
};
}
// FUNCTION: 0x00515320
void GUI::ScaleformManager::RemoveUnshownMovies() {
    std::vector<GuiMovie*> unshown(0);
    CollectUnshownMovies(&unshown);
    unsigned i=0;
    while(i<unshown.size()) {
        (*unshown.GetAt(i))->Step(0.0f,0.0f,false);
        ++i;
    }
    for(i=0; i<unshown.size(); ++i) {
        (*unshown.GetAt(i))->Reset();
        PairIB found;
        {
            ViewRef view(*unshown.GetAt(i));
            movies.Find(&found, view);
        }
        ((std::set<GuiMovie*>*)&movies)->FUN_00824B30(&found);
        ((Core*)&hoveredMovies)->VectorRemoveValue<void*>(unshown.GetAt(i));
        ((Core*)&draggedMovies)->VectorRemoveValue<void*>(unshown.GetAt(i));
        if(pressedMovie == *unshown.GetAt(i)) pressedMovie=0;
        delete *unshown.GetAt(i);
    }
}
