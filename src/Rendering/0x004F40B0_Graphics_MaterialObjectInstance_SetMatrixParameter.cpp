#include <windows.h>

namespace std {
    template<class K, class V> struct map {
        void* unk0;
        void* head;
        char unk8[0xc];
        void** find(void* out, const void* key);
        V& operator[](const void* key);
    };
}

namespace Graphics {
    class MaterialParameterNames {
    public:
        static MaterialParameterNames* Get();
        unsigned int GetOrAddId(const void* name);
    };

    class ParameterValueProvider {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Set(const void* value);
    };

    class MaterialObjectInstance {
    public:
        char pad0[0xa0];
        std::map<unsigned int, void*> matrixProviders;
        void* CreateMatrixProvider(void* value, bool byReference);
        void SetMatrixParameter(void* name, const void* value, bool byReference);
    };
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004F40B0
void Graphics::MaterialObjectInstance::SetMatrixParameter(void* name, const void* value, bool byReference)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    std::map<unsigned int, void*>& m = this->matrixProviders;
    void* head = m.head;
    struct Iter { void* a; void* b; } it;
    void** node = m.find(&it, &name);
    if (node[0] == 0 || node[0] != (void*)&m) {
        _invalid_parameter_noinfo();
    }
    if (node[1] != head) {
        ParameterValueProvider* p = (ParameterValueProvider*)m[&name];
        p->Set(value);
        return;
    }
    void* prov = this->CreateMatrixProvider(const_cast<void*>(value), byReference);
    m[&name] = prov;
}
