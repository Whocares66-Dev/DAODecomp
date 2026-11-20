// Candidate for 0x00511810 GuiMovieSet::FindByView.

struct GuiMovieIter {
    void* cont;
    void* node;
    GuiMovieIter& operator=(const GuiMovieIter& o) {
        cont = o.cont;
        node = o.node;
        return *this;
    }
};

struct SameViewPred {
    void* view;
    SameViewPred(const SameViewPred& o) {
        void* v = o.view;
        if (v != 0) {
            (**(void (__thiscall***)(void*))((char*)v + 8))(v);
        }
        view = v;
    }
    ~SameViewPred() {
        if (view != 0) {
            void** vt = *(void***)((char*)view + 8);
            ((void (__fastcall*)(void*, int))vt[1])(view, 0);
        }
    }
};

namespace std {
    GuiMovieIter* __cdecl find_if(GuiMovieIter* out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred);
}

// FUNCTION: 0x00511810
GuiMovieIter* __cdecl GuiMovieSet_FindByView(GuiMovieIter* __restrict out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred)
{
    GuiMovieIter tmp;
    GuiMovieIter* r = std::find_if(&tmp, first, last, pred);
    out->cont = r->cont;
    out->node = r->node;
    return out;
}
