#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
    class MaterialParameterNames {
    public:
        static MaterialParameterNames* Get();
        unsigned int GetOrAddId(void* name);
    };

    class ValueProvider {
    public:
        virtual void vf0();
        virtual void vf1();
        virtual void SetValue(void* value);
    };
}

namespace std {
    template<class K, class V> struct map {
        void* header;
        void* head;
        char rest[0xc];
        void* find(void* out, void* key);
        V& operator[](void* key);
    };
}

namespace Graphics {
    struct MapPair {
        void* first;
        void* second;
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x78];
        std::map<unsigned int, void*> vector4Providers;
        void* CreateVector4Provider(void* value, int byRef);
        void SetParameter(void* name, void* value, int byRef);
    };
}

// FUNCTION: 0x004F3F40
void Graphics::MaterialObjectInstance::SetParameter(void* name, void* value, int byRef)
{
    MapPair tmp;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    std::map<unsigned int, void*>* m = &vector4Providers;
    void* end = m->head;
    MapPair* it = (MapPair*)m->find(&tmp, &name);
    if (it->first == 0 || it->first != m)
        _invalid_parameter_noinfo();
    if (it->second != end) {
        void*& slot = (*m)[&name];
        ((ValueProvider*)slot)->SetValue(value);
        return;
    }
    void* p = CreateVector4Provider(value, byRef);
    (*m)[&name] = p;
}
