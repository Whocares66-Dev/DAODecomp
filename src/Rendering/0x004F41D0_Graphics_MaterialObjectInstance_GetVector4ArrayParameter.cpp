namespace std {
    template<class K, class V> struct map {
        void* unk0;
        void* head;
        V& operator[](const void* key);
        void* find(void* out, const void* key);
    };
}

namespace Graphics {
    class MaterialParameterNames {
    public:
        static MaterialParameterNames* Get();
        unsigned int FindId(const void* name);
    };

    struct MapIter {
        void* node;
        void* second;
    };

    struct ProviderBase {
        virtual void vf0();
        virtual void* Get();
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x19];
        std::map<unsigned int, void*> vector4ArrayProviders;
        void* GetVector4ArrayParameter(const void* name);
    };
}

void _invalid_parameter_noinfo();

// FUNCTION: 0x004F41D0
void* Graphics::MaterialObjectInstance::GetVector4ArrayParameter(const void* name)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (const void*)names->FindId(name);
    std::map<unsigned int, void*>* map = &this->vector4ArrayProviders;
    void* head = map->head;
    MapIter tmp;
    MapIter* it = (MapIter*)map->find(&tmp, &name);
    if (it->node == 0 || it->node != (void*)map)
        _invalid_parameter_noinfo();
    if (it->second != head) {
        void*& slot = this->vector4ArrayProviders.operator[](&name);
        ProviderBase* p = (ProviderBase*)slot;
        return p->Get();
    }
    return 0;
}
