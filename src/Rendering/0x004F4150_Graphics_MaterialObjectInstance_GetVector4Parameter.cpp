void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
    class MaterialParameterNames {
    public:
        static MaterialParameterNames* Get();
        unsigned int FindId(const void* name);
    };

    class Vector4Provider {
    public:
        virtual void* vf0();
        virtual void* GetValue();
    };
}

namespace std {
    template<class K, class V> struct map {
        void* unk0;
        void* head;
        char pad[8];
        void** find(void* out, const void* key);
        V& operator[](const void* key);
    };
}

namespace Graphics {
    class MaterialObjectInstance {
    public:
        char pad0[0x78];
        std::map<unsigned int, void*> vector4Providers;
        void* GetVector4Parameter(void* name);
    };
}

struct Pair2 {
    void* a;
    void* b;
};

// FUNCTION: 0x004F4150
void* Graphics::MaterialObjectInstance::GetVector4Parameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::map<unsigned int, void*>* m = &vector4Providers;
    void* head = m->head;
    Pair2 local;
    void** it = m->find(&local, (const void*)&name);
    if (*it == 0 || *it != (void*)m)
        _invalid_parameter_noinfo();
    if (it[1] != head) {
        Vector4Provider* p = (Vector4Provider*)(*m)[&name];
        return p->GetValue();
    }
    return 0;
}
