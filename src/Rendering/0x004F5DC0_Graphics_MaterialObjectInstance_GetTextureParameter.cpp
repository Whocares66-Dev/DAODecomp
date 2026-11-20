void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
    struct SynchSafePointer {
        int unk0;
    };
}

namespace std {
    struct _Tree_iter {
        void* cont;
        void* ptr;
    };
    template<class K> struct _Tree {
        void* find(void* outIterator, const K* key);
    };
    template<class K, class V> struct map : _Tree<K> {
        int unk0;
        void* head;
        V& operator[](const K& key);
        __forceinline _Tree_iter end() {
            _Tree_iter r;
            r.cont = this;
            r.ptr = head;
            return r;
        }
    };
}

namespace Graphics {
    struct MaterialParameterNames {
        static MaterialParameterNames* Get();
        unsigned int FindId(void* name);
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        std::map<unsigned int, Multithreading::SynchSafePointer> textureParameters;
        void* GetTextureParameter(void* name);
    };
}

// FUNCTION: 0x004F5DC0
void* Graphics::MaterialObjectInstance::GetTextureParameter(void* name)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->FindId(name);
    std::_Tree_iter e = textureParameters.end();
    std::_Tree_iter it;
    std::_Tree_iter* found = (std::_Tree_iter*)textureParameters.find(&it, (const unsigned int*)&name);
    if (found->cont == 0 || found->cont != e.cont) {
        _invalid_parameter_noinfo();
    }
    if (found->ptr != e.ptr) {
        return (void*)&textureParameters[*(const unsigned int*)&name];
    }
    return 0;
}
