namespace Multithreading {
    struct SynchSafePointer {
        int unk0;
    };
}

namespace std {
    template<class K, class V> struct map {
        V& operator[](const K& key);
    };
}

struct ResourceHandle {
    int unk0;
    void operator=(const ResourceHandle& other);
};

namespace Graphics {
    struct MaterialParameterNames {
        static MaterialParameterNames* Get();
        unsigned int GetOrAddId(void* name);
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        std::map<unsigned int, Multithreading::SynchSafePointer> textureParameters;
        void SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle);
    };
}

// FUNCTION: 0x004F5D80
void Graphics::MaterialObjectInstance::SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle)
{
    if (texture_handle->unk0 != 0) {
        MaterialParameterNames* names = MaterialParameterNames::Get();
        unsigned int id = names->GetOrAddId(name);
        ResourceHandle* h = (ResourceHandle*)&textureParameters[id];
        h->operator=(*texture_handle);
    }
}
