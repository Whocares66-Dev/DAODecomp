namespace Math {
class Vector4f {
public:
    float x, y, z, w;
};
}

namespace GraphicsStructures {
template<class T> class Array {
public:
    Array(unsigned int capacity);
    ~Array() throw();
    int pad[3];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int capacity);
    ~ECDynArray();
    int pad[3];
};
}

namespace GraphicsStructures {
template<> class Array<Array<Math::Vector4f> > : public ECBase::ECDynArray<ECBase::ECDynArray<Math::Vector4f> > {
public:
    Array(unsigned int capacity);
    ~Array() {}
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Graphics {
class IMeshExport {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual Graphics::IMeshExport* vf1C();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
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
    virtual unsigned char AddObjectMorphTargets(void*object8, void*preset, int flag);
    virtual unsigned char ExportObjectMorphXml(void*object8, void*name, void*arg);
    virtual unsigned char ExportObjectMorph(void*object8, void*name, int a, int b, int c);
    virtual bool FindObjectsByModelName(void*name, void*outVector);
    virtual void * GetObject(int handle);
    virtual void * GetRenderable(int handle);
    virtual bool DestroyObject(void*objectIface, int batched);
    virtual void vf5C();
    virtual void * GetUnitSphereDeviceMesh();
    virtual void * GetUnitBoxDeviceMesh();
    virtual void ReleaseDeviceResources();
    virtual void PurgeExpired();
    virtual void ExportObjectMeshXml(void*modelName, void*dir, void*name);
    virtual void WriteMeshGroupXml(void*stream, void*name, void*a1, void*a2, void*a3, void*a4, void*a5, void*a6);
    virtual void * OpenMeshXml(void*dir, void*name);
    virtual void CloseMeshXml(void*stream);
    virtual void * FindMesh(void*out, void*name);
    virtual void * FindOrLoadMesh(void*out, void*name, int unused);
    virtual void AddMesh(void*handle);
    virtual void * LoadMesh(void*out, void*name);
    virtual void * FindOrLoadMorph(void*out, void*name, void*device);
    virtual void * FindObjectBlueprint(void*out, void*name);
    virtual void AddObjectBlueprint(void*handle);
    virtual void * LoadObjectBlueprint(void*out, void*name);
    virtual void SetMaterialGlobalFlag(int flag);
    virtual unsigned char GetMaterialGlobalFlag();
};
}

// FUNCTION: 0x00577B70
void GraphicsStructures::GraphicsStructuresManager::ExportObjectMeshXml(void* modelName, void* dir, void* name)
{
    GraphicsStructures::Array<Math::Vector4f> a0(0);
    GraphicsStructures::Array<Math::Vector4f> a1(0);
    GraphicsStructures::Array<Math::Vector4f> a2(0);
    GraphicsStructures::Array<Math::Vector4f> a3(0);
    GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> > a4(0);
    std::vector<void*> v(0);
    Graphics::IMeshExport* dev = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
    dev->vfF4(modelName, &a0, &a1, &a2, &a3, &a4, &v);
    void* stream = OpenMeshXml(dir, name);
    WriteMeshGroupXml(stream, name, &a0, &a1, &a2, &a3, &a4, &v);
    CloseMeshXml(stream);
}
