extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

class Stub {
public:
    void* GetAddress_0x4();
};

namespace Graphics {
class MaterialSemantic;
}

namespace std {
template <class T>
class vector {
public:
    int count() const { return first == 0 ? 0 : last - first; }
    T* At(unsigned int index) {
        if (first != 0) {
            if (index < (unsigned int)count()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < (unsigned int)count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int alval;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace Graphics {
class Material {
public:
    char pad0[0x8];
    std::vector<MaterialSemantic*> semantics;
    void* FindSemanticByName(void* name);
};
}

// FUNCTION: 0x00503140
void* Graphics::Material::FindSemanticByName(void* name) {
    Stub* result = 0;
    if (semantics.first != 0) {
        unsigned int i = semantics.last - semantics.first;
        if (i != 0) {
            do {
                --i;
                Stub* sem = (Stub*)*semantics.At(i);
                if (((ECBase::ECString*)sem->GetAddress_0x4())->EqualsNoCase((ECBase::ECString*)name)) {
                    result = sem;
                    break;
                }
            } while (i != 0);
        }
    }
    return result;
}
