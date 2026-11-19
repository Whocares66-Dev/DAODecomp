namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

struct RefHandle {
    int pad0[2];
    bool flag;
};

template<class K, class V>
struct Map {
    V* Find(V* result, K* key);
};

struct MaterialObject {
    char pad0[0x78];
    Map<unsigned int, RefHandle> textureDefaults;
    bool HasTextureParameter(void* name);
};
}

// FUNCTION: 0x004FF330
bool Graphics::MaterialObject::HasTextureParameter(void* name)
{
    RefHandle result;
    unsigned int key = MaterialParameterNames::Get()->GetOrAddId(name);
    RefHandle* found = textureDefaults.Find(&result, &key);
    return found->flag;
}
