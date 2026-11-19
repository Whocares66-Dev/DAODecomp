namespace std {
    template<class K, class V> struct map {
        int unk0;
        void* head;
        int size;
        int unk1[2];
        void _Erase(void* node);
        void clear();
    };
}

namespace Graphics {
    struct TextureParameterMap {
        std::map<unsigned int, void*> map;
        int unk;
    };

    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        TextureParameterMap textureParameters;
        std::map<unsigned int, void*> vector4ArrayProviders;
        std::map<unsigned int, void*> vector4Providers;
        std::map<unsigned int, void*> floatProviders;
        std::map<unsigned int, void*> matrixProviders;
        void ClearParameters();
    };
}

// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    std::map<unsigned int, void*>* m = &this->textureParameters.map;
    void* head = m->head;
    m->_Erase(((void**)head)[1]);
    head = m->head;
    ((void**)head)[1] = head;
    m->size = 0;
    head = m->head;
    ((void**)head)[0] = head;
    m = (std::map<unsigned int, void*>*)m->head;
    ((void**)m)[2] = m;
    this->vector4Providers.clear();
    this->vector4ArrayProviders.clear();
    this->floatProviders.clear();
    this->matrixProviders.clear();
}
