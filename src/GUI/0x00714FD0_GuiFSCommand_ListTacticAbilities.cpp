extern "C" void _invalid_parameter_noinfo();

namespace std {
class ios_base {
public:
    void clear(int state, bool reraise);
};

template<class C> class char_traits {};
template<class T> class allocator {};

template<class C, class Traits> class basic_istream {
public:
    basic_istream& operator>>(unsigned& value);
    basic_istream& operator>>(int& value);
    int pad0[2];
};

template<class C, class Traits> class basic_ostream {
public:
    int pad0[2];
};

typedef basic_ostream<wchar_t, char_traits<wchar_t> > wostream;
wostream& operator<<(wostream& stream, const char* text);

template<class C, class Traits, class Alloc> class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();
    basic_istream<C, Traits> in;
    basic_ostream<C, Traits> out;
    int pad10[(0x88 - 0x10) / 4];
};

typedef basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstringstream;

template<class T> class vector {
public:
    explicit vector(unsigned count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& front() {
        T* it = first;
        if (it > last) _invalid_parameter_noinfo();
        if (it >= last) _invalid_parameter_noinfo();
        return *it;
    }

    __forceinline T* data() {
        return size() ? &front() : 0;
    }

    int pad0;
    T* first;
    T* last;
    T* end;
};
}

class GFxMovieView;
struct RefOps {
    void (__fastcall *addRef)(GFxMovieView*, void*);
    void (__fastcall *release)(GFxMovieView*, void*);
};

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
    virtual bool SetVariableArray(int type, const char* path, unsigned index,
                                  const void* data, unsigned count, int setType);

    int unk4;
    RefOps* ops08;
};

template<class T> class GPtr {
public:
    T* pObject;
    __forceinline T* operator->() const { return pObject; }
    ~GPtr() {
        if (pObject) pObject->ops08->release(pObject, 0);
    }
};

class GuiMovie {
public:
    static const char s_fscRetvalPath[];
    GPtr<GFxMovieView> GetMovieView();
};

class PartyTactics {
public:
    static bool ListAbilities(unsigned creature, int target, int conditionBase, std::vector<unsigned>* out);
};

class GuiFSCommand {
public:
    static void ListTacticAbilities(GuiMovie* movie, const char* text);
};

__forceinline char* GetStreamIos(std::wstringstream& stream) {
    char* self = reinterpret_cast<char*>(&stream);
    return self + (*reinterpret_cast<int**>(self))[1];
}

__forceinline int ReadInt(std::wstringstream& stream) {
    int value = 0;
    stream.in >> value;
    return value;
}

// FUNCTION: 0x00714FD0
void GuiFSCommand::ListTacticAbilities(GuiMovie* movie, const char* text) {
    std::wstringstream stream;
    char* ios = GetStreamIos(stream);
    int state = *reinterpret_cast<void**>(ios + 0x28) ? 0 : 4;
    reinterpret_cast<std::ios_base*>(ios)->clear(state, false);
    stream.out << text;

    unsigned creature = 0xffffffff;
    stream.in >> creature;
    int target = ReadInt(stream);
    int conditionBase = 0;
    stream.in >> conditionBase;

    std::vector<unsigned> abilities(0);
    PartyTactics::ListAbilities(creature, target, conditionBase, &abilities);
    movie->GetMovieView()->SetVariableArray(0, GuiMovie::s_fscRetvalPath, 0,
                                            abilities.data(), abilities.size(), 1);
}