extern "C" void __cdecl _invalid_parameter_noinfo();
extern void* DAT_00c31250;

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> struct vector {
    int unk00;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    T& At(unsigned int idx)
    {
        if (idx < this->size())
            return (*this)[idx];
        return *(T*)&DAT_00c31250;
    }
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
    int unk04;
};

class MaterialLogicTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTemp();
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const std::wstring& n);
    virtual void SetTechnique(void* child);
    virtual void AddPass();
    virtual void AddTestFlags(unsigned int flags);
    virtual ~MaterialLogicTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;
    ECBase::ECDynArray<MaterialBuilderTemp*> data;
    int pad34[2];
    MaterialBuilderTemp* technique;
};
}

class Core {
public:
    void VectorClear(char clear);
};

// FUNCTION: 0x0050BB20
Graphics::MaterialLogicTemp::~MaterialLogicTemp()
{
    unsigned int i = data.size();
    while (i != 0) {
        --i;
        delete data.At(i);
        data.At(i) = 0;
    }
    ((Core*)&data)->VectorClear(0);
    if (technique != 0) {
        delete technique;
    }
}
