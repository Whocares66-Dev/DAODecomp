extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace Graphics { class MaterialLogicBlock; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < size()) return (T&)std::vector<void*>::operator[](i);
        return s_default;
    }
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
class MaterialTechnique : public IMemoryFootprint {
public:
    virtual ~MaterialTechnique();
};
class MaterialLogicBlock : public IMemoryFootprint {
public:
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    bool flag18;
    int unk1C;
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int*, int*);
};
}
// FUNCTION: 0x00507570
Graphics::MaterialLogicBlock::~MaterialLogicBlock() {
    if (technique14) {
        delete technique14;
        technique14 = 0;
    }
    ECBase::ECDynArray<MaterialLogicBlock*>* fp = &children;
    if (fp->first) {
        unsigned i = fp->last - fp->first;
        if (i) do {
            --i;
            delete (*fp)[i];
        } while (i);
    }
}
