namespace Multithreading {
class SynchSafePointer {
public:
    void* handle;
    int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Graphics {
class MaterialParameterBlock;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return *(_Myfirst + i);
    }
    T& AtOrDefault(unsigned int i)
    {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
    struct iterator {
        const vector* _Mycont;
        T* _Ptr;
        iterator(T* p, const vector* c) : _Mycont(c), _Ptr(p) {}
        T& operator*() const { return *_Ptr; }
        iterator& operator+=(int n) { _Ptr += n; return *this; }
        iterator operator+(int n) const { iterator tmp = *this; return tmp += n; }
    };
    iterator begin() { return iterator(_Myfirst, this); }
};
}

namespace Graphics {
class MaterialParameterBlock {
public:
    virtual ~MaterialParameterBlock();
    virtual void Reset();
    virtual void Allocate();
    virtual bool Apply(void* a, void* b, void* c, MaterialParameterBlock* d, bool e);
};

class MaterialObjectManager {
public:
    Multithreading::SynchSafePointer GetObject(const void* name);
    static MaterialObjectManager* Get();
};

class MaterialObjectInstance {
public:
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual bool Render(void* a, void* b, void* c);
    virtual void VisitResources(void* sink);
    char pad4[0xc];
    bool flag10;
    char pad11[0x1b];
    std::vector<MaterialParameterBlock*> passBlocks;

    void PreparePassBlock(MaterialParameterBlock* pass, unsigned int index);
    void ApplyPassParameters(MaterialParameterBlock* pass, unsigned int index);
    void SetMaterialObject(void* objectHandle);
    bool RenderPasses(void* p1, void* p2, void* p3, MaterialParameterBlock* pass, unsigned int idx);
    static const wchar_t s_fallbackMaterialObjectName[];
};
}

// FUNCTION: 0x004F4AC0
bool Graphics::MaterialObjectInstance::RenderPasses(void* p1, void* p2, void* p3, MaterialParameterBlock* pass, unsigned int idx)
{
    if (!flag10)
        return Render(p1, p2, p3);
    PreparePassBlock(pass, idx);
    ApplyPassParameters(pass, idx);
    MaterialParameterBlock* block = passBlocks.AtOrDefault(idx);
    bool result = pass->Apply(p1, p2, p3, block, false);
    if (!result) {
        MaterialObjectManager* m = MaterialObjectManager::Get();
        Multithreading::SynchSafePointer tmp = m->GetObject(s_fallbackMaterialObjectName);
        SetMaterialObject(&tmp);
        flag10 = false;
    }
    return result;
}
