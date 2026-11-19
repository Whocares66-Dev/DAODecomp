namespace Graphics {
    class MaterialParameterNames {
    public:
        unsigned int FindId(void* name);
        static MaterialParameterNames* Get();
    };
}

void __cdecl _invalid_parameter_noinfo();

namespace std {
    template<class K, class V> struct map {
        struct Pair { void* first; void* second; };
        void* unk0;
        void* head;
        Pair* find(Pair* out, void* key);
        void** MapFindValue(const void* key);
    };
}

namespace Graphics {
    struct FloatProvider {
        virtual void* vf0();
        virtual float* Evaluate();
    };

    class MaterialObjectInstance {
    public:
        char pad0[0x8c];
        std::map<unsigned int, void*> floatProviders;
        float* GetFloatParameter(void* name);
    };
}

// FUNCTION: 0x004F2FD0
float* Graphics::MaterialObjectInstance::GetFloatParameter(void* name)
{
    Graphics::MaterialParameterNames* pn = Graphics::MaterialParameterNames::Get();
    name = (void*)pn->FindId(name);
    std::map<unsigned int, void*>* m = &this->floatProviders;
    void* head = m->head;
    std::map<unsigned int, void*>::Pair out;
    std::map<unsigned int, void*>::Pair* r = m->find(&out, &name);
    if (r->first == 0 || r->first != (void*)m) {
        _invalid_parameter_noinfo();
    }
    if (r->second != head) {
        void** v = this->floatProviders.MapFindValue(&name);
        FloatProvider* p = (FloatProvider*)*v;
        return p->Evaluate();
    }
    return 0;
}
