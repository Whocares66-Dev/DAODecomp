namespace Graphics {
    class MaterialParameterNames {
    public:
        static MaterialParameterNames* Get();
        unsigned int FindId(void* name);
    };

    class FloatProvider {
    public:
        virtual ~FloatProvider() {}
    };
}

void _invalid_parameter_noinfo();

namespace std {
    template<class K, class V> struct map {
        int pad0;
        int head;
        int* find(void* out, void* key);
        V& operator[](void* key);
        void FUN_005197F0(void* key);
    };
}

namespace Graphics {
    class MaterialObjectInstance {
    public:
        char pad0[0x8c];
        std::map<unsigned int, Graphics::FloatProvider*> vector4Providers;
        void RemoveFloatParameter(void* name);
    };
}

// FUNCTION: 0x004F3D40
void Graphics::MaterialObjectInstance::RemoveFloatParameter(void* name)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::map<unsigned int, Graphics::FloatProvider*>* m = &this->vector4Providers;
    int head = m->head;
    int iter[2];
    int* r = m->find(iter, &name);
    if (r[0] == 0 || r[0] != (int)m)
        _invalid_parameter_noinfo();
    if (r[1] != head) {
        FloatProvider* p = (*m)[&name];
        if (p != 0)
            delete p;
        m->FUN_005197F0(&name);
    }
}
