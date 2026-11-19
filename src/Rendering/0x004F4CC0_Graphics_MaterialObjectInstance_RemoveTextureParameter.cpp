namespace std {
    template<class K>
    struct _Tree {
        void* head;
        unsigned int size;
        void* find(void* out, const K* key);
        void erase(const K* key);
    };
}

namespace Graphics {
    class MaterialParameterNames {
    public:
        unsigned int FindId(void* name);
        static MaterialParameterNames* Get();
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        std::_Tree<unsigned int> textureParameters;
        void RemoveTextureParameter(void* name);
    };
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004F4CC0
void Graphics::MaterialObjectInstance::RemoveTextureParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::_Tree<unsigned int>* tree = &textureParameters;
    unsigned int sz = tree->size;
    int iter[2];
    void* found = tree->find(iter, (const unsigned int*)&name);
    if (*(void**)found == 0 || *(void**)found != tree) {
        _invalid_parameter_noinfo();
    }
    if (((unsigned int*)found)[1] != sz) {
        tree->erase((const unsigned int*)&name);
    }
}
