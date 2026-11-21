namespace Math { struct VectorUA4f; }
namespace ECBase { template<class T> struct ECDynArray; }
namespace Core {
template <class K, class V>
struct Map {
    void Find(void* result, K* key);
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int FindId(void* name);
};


struct Iterator {
    int* volatile arr;
    char* volatile index;
    __forceinline ECBase::ECDynArray<Math::VectorUA4f>* operator*() const {
        char* n; int* a = arr;
        if (a) { n = index; } else { _invalid_parameter_noinfo(); n = index; }
        if (n == (char*)a[1]) _invalid_parameter_noinfo();
        return (ECBase::ECDynArray<Math::VectorUA4f>*)(n + 0x10);
    }
};
struct FindResult {
    Iterator it;
    bool found;
};

struct MaterialObject {
    char pad0[0x90];
    Core::Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    ECBase::ECDynArray<Math::VectorUA4f>* FindVector4ArrayParameter(void* param_1);
};
}

// FUNCTION: 0x004FF730
ECBase::ECDynArray<Math::VectorUA4f>* Graphics::MaterialObject::FindVector4ArrayParameter(void* param_1)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    param_1 = (void*)names->FindId(param_1);
    FindResult r;
    vector4ArrayDefaults.Find(&r, (unsigned int*)&param_1);
    if (r.found) {
        return *r.it;
    }
    return 0;
}
