extern "C" void _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    T& front() {
        T* f = first;
        if (!(f <= last)) _invalid_parameter_noinfo();
        if (!(f < last)) _invalid_parameter_noinfo();
        return *f;
    }
    T* data() { return size() != 0 ? &front() : 0; }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    int pad0;
    T* first;
    T* last;
    T* end;
};
}

class GFxMovieView {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void SetVariableArray(int unused, const char* name, int zero, void* data, int count, int flag);
    int unk4;
    void (__thiscall **cb)(void* self);
};

struct Ptr {
    GFxMovieView* p;
    GFxMovieView* operator->() const { return p; }
    ~Ptr() {
        if (p) ((void (__fastcall *)(void*, int))p->cb[1])(p, 0);
    }
};

class GuiMovie {
public:
    static const char s_fscRetvalPath[];
    Ptr GetMovieView();
};

namespace PartyTactics {
    bool __cdecl ListTargets(unsigned creature, std::vector<unsigned>* ids, std::vector<unsigned>* objects);
}

class GuiFSCommand {
public:
    static void ListTacticTargets(GuiMovie* param_1, char* param_2);
};

extern "C" int atoi(const char* s);

// FUNCTION: 0x00714860
void GuiFSCommand::ListTacticTargets(GuiMovie* param_1, char* param_2)
{
    std::vector<unsigned> ids(0);
    std::vector<unsigned> objects(0);
    unsigned creature = atoi(param_2);
    PartyTactics::ListTargets(creature, &ids, &objects);
    param_1->GetMovieView()->SetVariableArray(0, GuiMovie::s_fscRetvalPath, 0, ids.data(), ids.size(), 1);
    param_1->GetMovieView()->SetVariableArray(0, "_root.fsc_retval2", 0, objects.data(), objects.size(), 1);
}
