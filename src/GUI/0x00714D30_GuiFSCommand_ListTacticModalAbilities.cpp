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

class MovieView {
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
    virtual void SetVariable(int unused, const char* name, int zero, void* data, int count, int flag);
    int unk4;
    void (__thiscall **cb)(void* self);
};

struct Ptr {
    MovieView* p;
    MovieView* operator->() const { return p; }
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
    bool ListModalAbilities(int target, std::vector<unsigned int>* out);
}

class GuiFSCommand {
public:
    static void ListTacticModalAbilities(GuiMovie* param_1, char* param_2);
};

extern "C" int atoi(const char* s);

// FUNCTION: 0x00714D30
void GuiFSCommand::ListTacticModalAbilities(GuiMovie* param_1, char* param_2)
{
    std::vector<unsigned int> items(0);
    int n = atoi(param_2);
    PartyTactics::ListModalAbilities(n, &items);
    param_1->GetMovieView()->SetVariable(0, GuiMovie::s_fscRetvalPath, 0, items.data(), items.size(), 1);
}
