#include <algorithm>
#include <string.h>
struct Iter {
    void* cont;
    int* node;
    Iter& operator=(const Iter& x) { memcpy(this,&x,8); return *this; }
    bool operator!=(const Iter& x) const { return node != x.node; }
    Iter& operator++() { ++node; return *this; }
    int& operator*() const { return *node; }
};
struct Pred {
    void* view;
    Pred(const Pred& o) { void* v=o.view; if(v) (**(void (__thiscall***)(void*))((char*)v+8))(v); view=v; }
    ~Pred() { if(view) { void** vt=*(void***)((char*)view+8); ((void (__fastcall*)(void*, int))vt[1])(view,0); } }
    bool operator()(int x) const;
};
// FUNCTION: 0x00528890 std::find_if
void* force_it = (void*)(Iter(*)(Iter,Iter,Pred))&std::find_if<Iter,Pred>;



