namespace Graphics {
    class MaterialParameterNames {
    public:
        unsigned int FindId(void* name);
        static MaterialParameterNames* Get();
    };
}

namespace std {
    template<class K, class V> struct map {
        void* find(void* out, void* key);
        V& operator[](void* key);
        void erase(void* key);
        void* unk0;
        void* head;
    };
}

void _invalid_parameter_noinfo();

namespace Graphics {
    struct Vector4ArrayProvider {
        virtual void Release(int freeMem);
    };

    struct MaterialObjectInstance_Iter {
        void* node;
        void* second;
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x64];
        std::map<unsigned int, void*> vector4ArrayProviders;
        void RemoveVector4ArrayParameter(void* name);
    };
}

// FUNCTION: 0x004F3E40
void Graphics::MaterialObjectInstance::RemoveVector4ArrayParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::map<unsigned int, void*>* m = &vector4ArrayProviders;
    void* head = m->head;
    MaterialObjectInstance_Iter it;
    MaterialObjectInstance_Iter* p = (MaterialObjectInstance_Iter*)m->find(&it, &name);
    if (p->node == 0 || p->node != m)
        _invalid_parameter_noinfo();
    if (p->second != head) {
        void** slot = (void**)&m->operator[](&name);
        if (*slot != 0)
            ((Graphics::Vector4ArrayProvider*)*slot)->Release(1);
        m->erase(&name);
    }
}
