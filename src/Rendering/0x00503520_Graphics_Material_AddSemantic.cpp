extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template <class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    int size() { return first == 0 ? 0 : last - first; }
    T* At(unsigned i) {
        if (first != 0) {
            if (i < (unsigned)size()) return &(*this)[i];
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < (unsigned)size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    void push_back(const T& v);
    static T s_default;
};

class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

class Stub {
public:
    void* GetAddress_0x4();
};

namespace Graphics {
class MaterialSemantic;

class Material {
public:
    virtual ~Material();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void FindSemanticByName();
    virtual void vf1C();
    virtual void VisitPassShaders();
    virtual void AddSemantic(MaterialSemantic* semantic);
    virtual void vf28();
    virtual bool SetDefaultSemantic(void* semantic);
    virtual void Validate();
    virtual void DeleteSemantics();
    int unk4;
    std::vector<MaterialSemantic*> semantics;
    static std::wstring s_defaultSemanticName;
};
}

// FUNCTION: 0x00503520
void Graphics::Material::AddSemantic(MaterialSemantic* semantic) {
    if (semantic != 0) {
        unsigned count = semantics.size();
        unsigned i = count;
        while (i != 0) {
            --i;
            void* elem = (void*)*semantics.At(i);
            if (((ECBase::ECString*)((Stub*)elem)->GetAddress_0x4())->operator==(*(ECBase::ECString*)((Stub*)semantic)->GetAddress_0x4())) {
                return;
            }
        }
        bool isDefault = ((ECBase::ECString*)((Stub*)semantic)->GetAddress_0x4())->operator==(*(ECBase::ECString*)&s_defaultSemanticName);
        if (isDefault || count == 0) {
            SetDefaultSemantic(semantic);
        }
        semantics.push_back(semantic);
    }
}
