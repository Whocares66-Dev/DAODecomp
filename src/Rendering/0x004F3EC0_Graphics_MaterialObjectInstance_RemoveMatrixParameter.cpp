void __cdecl _invalid_parameter_noinfo();

struct MapFindResult {
    void* node;
    void* value;
};

namespace std {
    template<class K, class V> struct map {
        int unk0;
        void* head;
        MapFindResult* find(MapFindResult* out, void* key);
        V& operator[](void* key);
        void FUN_005197F0(void* key);
    };
}

namespace Graphics {
    struct MaterialParameterNames {
        static MaterialParameterNames* Get();
        unsigned int FindId(void* name);
    };

    struct MatrixProvider {
        virtual void vf00(int flags);
    };

    class MaterialObjectInstance {
    public:
        char pad0[0xa0];
        std::map<unsigned int, void*> matrixProviders;
        void RemoveMatrixParameter(void* name);
    };
}

// FUNCTION: 0x004F3EC0
void Graphics::MaterialObjectInstance::RemoveMatrixParameter(void* name)
{
    MapFindResult it;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::map<unsigned int, void*>* m = &matrixProviders;
    void* head = m->head;
    MapFindResult* r = m->find(&it, &name);
    if (r->node == 0 || r->node != (void*)m)
        _invalid_parameter_noinfo();
    if (r->value != head) {
        MatrixProvider* p = (MatrixProvider*)(*m)[&name];
        if (p != 0)
            p->vf00(1);
        m->FUN_005197F0(&name);
    }
}
