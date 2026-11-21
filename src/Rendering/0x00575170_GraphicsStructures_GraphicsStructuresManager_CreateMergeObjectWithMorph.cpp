namespace Stub {
int GetDword_0x0();
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    int unk4;
    T* Get();
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GraphicsStructures {
class Object {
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
    virtual void vfC0(); virtual bool SetMorph(Multithreading::SynchSafePointer<void>* out, int flag);
};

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
    virtual Multithreading::SynchSafePointer<void> GetMorph(void*name);
};
}

// FUNCTION: 0x00575170
void * GraphicsStructures::GraphicsStructuresManager::CreateMergeObjectWithMorph(void*name, int a, int b, int c, int d)
{
    if (*(int*)((char*)name + 0x14) == 0) {
        return 0;
    }
    Multithreading::SynchSafePointer<void> morph = GetMorph(name);
    if (morph.target == 0) {
        return 0;
    }
    char* base = (char*)morph.Get();
    GraphicsStructures::Object* p = (GraphicsStructures::Object*)CreateMergeObject(base + 0x90, (void*)a, b, c, d);
    if (p != 0) {
        p->SetMorph(&morph, 0);
    }
    return p;
}


