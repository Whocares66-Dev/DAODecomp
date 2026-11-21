namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
template<class T> class list {
public:
    list(int unused);
    ~list();
    int pad[7];
};
}

namespace Core { template<class T> class ListQueue { public: ListQueue(int); ~ListQueue(); int pad[7]; }; }

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(int unused);
    ~ECDynArray();
    int pad[4];
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int strongCount;
    int mutexPad[4];
};

template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};

template<class T> class SynchSafePointer {
public:
    int ptr;
};
}

namespace Math {
struct Vector4f {
    Vector4f() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    float x, y, z, w;
};
}

namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; }; }

namespace GraphicsStructures {
class ObjectNodeBlueprint;
class ModelExport;

class ObjectBlueprint : public Multithreading::SynchSafePointerList<ObjectBlueprint>, public Graphics::IMemoryFootprint {
public:
    ObjectBlueprint();
    virtual ~ObjectBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
private:
    std::wstring unk8;
    std::vector<std::wstring> meshNames;
    std::vector<Multithreading::SynchSafePointer<int> > meshes;
    ObjectNodeBlueprint* rootNodeBlueprint;
    unsigned int readerWord;
    std::wstring faceFxActorName;
    void* faceFxActor;
    int unk6C;
    int instanceCount;
    unsigned int intArraySize;
    bool sortExportValues;
    unsigned int exportValueCount;
    ECBase::ECDynArray<ModelExport> exports;
    bool hasRemoteMaterial;
    bool remoteMaterialInvertFresnel;
    float remoteMaterialFresnelFalloff;
    int unk98[2];
    Math::Vector4f remoteMaterialTint;
    std::wstring remoteMaterialDecal;
    float remoteMaterialAlpha;
    float presimulateTime;
    int unkD4[3];
    Math::Vector4f boxMin;
    Math::Vector4f boxMax;
    float unk100;
    Core::ListQueue<int> unk104;
};
}

// FUNCTION: 0x00568A30
GraphicsStructures::ObjectBlueprint::ObjectBlueprint()
    : Multithreading::SynchSafePointerList<ObjectBlueprint>(), meshNames(0), meshes(0), rootNodeBlueprint(0),
      faceFxActorName(), faceFxActor(0), unk6C(1), instanceCount(0), intArraySize(0),
      sortExportValues(false), exportValueCount(0), exports(0), hasRemoteMaterial(false),
      remoteMaterialInvertFresnel(false), remoteMaterialFresnelFalloff(1.0f),
      remoteMaterialTint(1.0f, 1.0f, 1.0f, 1.0f), remoteMaterialDecal(), remoteMaterialAlpha(0.0f),
      presimulateTime(0.0f), boxMin(), boxMax(), unk100(0.0f), unk104(0)
{
}



