namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    union { wchar_t buf[8]; int pad0[4]; };
    int pad1;
    int size;      // +0x14
    int pad2;
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    V& operator[](const K& key);
};
}

class IGraphicsStructure {
public:
    virtual void vf00(int flags);
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual int vf164();
    virtual int vf168();
    virtual int vf16C();
};

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual IGraphicsStructure* vf0C(std::wstring* name);
};
}

namespace EC {
class ModelPlacementArray {
public:
    void* Data();
    int unk0;
    unsigned int count;   // +0x04
};
}

class CRoom {
public:
    virtual ~CRoom() {}
    virtual bool IsLoaded();
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void* arg1, void* arg2);
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void Load(int index, void* layout, bool background);
    virtual void SetState();
    virtual void Unload(void* layout, int arg2);
    virtual int GetIndex();
    virtual void* GetModelPlacements();
    virtual unsigned int GetModelPlacementCount();
    virtual void* GetName();
    virtual float GetFogMaxDistance();
    virtual float GetFogMinDistance();
    virtual float GetFogMaxIntensity();
    virtual void vf40();
    virtual void SetFogMaxDistance(float value);
    virtual void SetFogMinDistance(float value);
    virtual void SetFogMaxIntensity(float value);
    virtual int GetState();
    virtual bool CanSeeRoom(int roomNumber);
    virtual void SetSeen(int state, int immediate);
    virtual void UpdateDarkness(float seconds);
    virtual void Update(float seconds, void* layout);
    virtual void* GetCollisionTreeForest();
    virtual void* GetPlainTreeForest();
    virtual float GetDarknessLevel();
    virtual void SetFadeEnabled(bool lit);
    virtual bool IsLoadPending();
    virtual void CountModelUses(void* counts);
    virtual void Show(bool shown);
};

__forceinline void StoreInt(char* p, int v) { *(volatile int*)p = v; }

// FUNCTION: 0x005D3430
void CRoom::CountModelUses(void* counts)
{
    EC::ModelPlacementArray* arr = (EC::ModelPlacementArray*)GetModelPlacements();
    unsigned char* data = (unsigned char*)arr->Data();
    if (arr->count > 0) {
        unsigned char* p = data + 0xb0;
        unsigned int n = arr->count;
        do {
            std::wstring* name = (std::wstring*)p;
            if (name->size != 0) {
                IGraphicsStructure* g = GraphicsStructures::GraphicsStructuresManager::Get()->vf0C(name);
                if (g != 0) {
                    {
                        std::wstring key;
                        key = *name;
                        char vals[8];
                        StoreInt(vals, g->vf168());
                        StoreInt(vals + 4, g->vf16C());
                        int* c1 = &((stdext::hash_map<std::wstring, int>*)counts)->operator[](key);
                        int* c2 = &((stdext::hash_map<std::wstring, int>*)counts)->operator[](key);
                        *c2 = *c1 + 1;
                    }
                    g->vf00(1);
                }
            }
            p += 0x140;
            --n;
        } while (n > 0);
    }
}
