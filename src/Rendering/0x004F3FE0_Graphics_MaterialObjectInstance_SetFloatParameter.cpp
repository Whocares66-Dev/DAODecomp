#include <windows.h>

void* operator_new(unsigned int size);
void __cdecl _invalid_parameter_noinfo();

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template<class K, class V> struct map {
    int* find(void* out, void* key);
    V* operator[](void* key);
    int unk0;
    void* head;
    int unk8, unkC, unk10;
};
}

namespace Graphics {
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

class MaterialObjectInstance {
public:
    template<class T> struct ParameterAccessByReference {
        ParameterAccessByReference(void* v) : value((T*)v) {}
        T* value;
    };
    template<class T> struct ParameterAccessByValue {
        ParameterAccessByValue(const void* src) : value(*(const T*)src) {}
        T value;
    };
    template<class T> class IParameterValueProvider {
    public:
        virtual ~IParameterValueProvider() {}
        virtual void* Get() = 0;
        virtual void Set(const T* value) = 0;
    };
    template<class T, class A> class ParameterValueProvider : public IParameterValueProvider<T> {
    public:
        ParameterValueProvider(void* src) : access(src) {}
        virtual ~ParameterValueProvider() {}
        virtual void* Get() { return &access.value; }
        virtual void Set(const T* v) {}
        A access;
    };
    char pad0[0x8c];
    std::map<unsigned int, void*> floatProviders;
    void SetFloatParameter(void* name, float* value, bool byReference);
};
}

typedef Graphics::MaterialObjectInstance::ParameterValueProvider<float, Graphics::MaterialObjectInstance::ParameterAccessByReference<float> > RefProv;
typedef Graphics::MaterialObjectInstance::ParameterValueProvider<float, Graphics::MaterialObjectInstance::ParameterAccessByValue<float> > ValProv;

// FUNCTION: 0x004F3FE0
void Graphics::MaterialObjectInstance::SetFloatParameter(void* name, float* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    std::map<unsigned int, void*>* m = &floatProviders;
    void* head = m->head;
    int pair[2];
    int* r = m->find(pair, &name);
    if (r[0] == 0 || r[0] != (int)m) {
        _invalid_parameter_noinfo();
    }
    if (r[1] != (int)head) {
        void** slot = (*m)[&name];
        ((Graphics::MaterialObjectInstance::IParameterValueProvider<float>*)*slot)->Set(value);
        return;
    }
    void* p;
    if (byReference) p = new RefProv(value);
    else p = new ValProv(value);
    void** slot2 = (*m)[&name];
    *slot2 = p;
}
