namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    void operator=(void* src);
};
}

namespace GraphicsStructures {
class ObjectParams {
public:
    ObjectParams();
    ~ObjectParams();
    std::wstring name1;
    char pad1[0x1c];
    int a;
    int b;
    int c;
    std::wstring name3;
    std::wstring variant;
    int tail[4];
};
}

namespace Graphics {
class IGraphicsStructuresManager {
public:
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    virtual ~GraphicsStructuresManager();
    virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
    virtual void * CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant);
    virtual void * CreateObject(void*objectParams);
    virtual void * CreateObjectDirect(void*name, void*objectName, int a3, int pool, int w1, int w2, int w3, void*replaceNode, void*variant, void*lightmaps);
    virtual void * CreateCrustObject(void*name, void*name2, int a3, int a4, int a5, int a6);
    virtual void * CreateCrustObjectDirect(void*name, void*effectName, void*target, int a4, int pool, int w1, int w2, int w3);
    virtual void * CreatePolygonObject(void*points, unsigned int count, int a, int b);
    virtual void RegisterObject(void*object);
    virtual void UnregisterObject(void*object);
    virtual void * FindByName(void*name);
    virtual void * CreateMergeObject(void*a, void*b, int c, int d, int e);
    virtual void * CreateMergeObjectDirect(void*partNames, void*objectName, int a3, int pool, int w1, int w2, int w3);
    virtual void * CreateMergeObjectWithMorph(void*name, int a, int b, int c, int d);
    virtual void ApplyLightmapToExistingModel(void*object, void*block, int a3, int pool);
    virtual void * GetMorph(void*out, void*name);
};
}

// FUNCTION: 0x005784A0
void * GraphicsStructures::GraphicsStructuresManager::CreateObjectFromArgs(void*name, void*name2, int a, int b, int c, void*name3, void*variant)
{
    void* v = variant;
    ObjectParams params;
    params.name1 = name;
    ((std::wstring*)&params.pad1)->operator=(name2);
    params.a = a;
    params.b = b;
    params.c = c;
    params.name3 = name3;
    params.variant = v;
    void* result = this->CreateObject(&params);
    return result;
}
