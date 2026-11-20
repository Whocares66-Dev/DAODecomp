namespace std {
template<class T> struct list { ~list(); int pad[4]; };
struct wstring {
    int pad[7];
    wstring(const wchar_t*);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad[6];
};
class SynchSafePointer {
public:
    int pad[1];
};
template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace GraphicsStructures {
class ObjectBlueprint;
struct ListHolder { int pad[4]; };
struct Tail7 { int pad[1]; Tail7(); ~Tail7() { for (int i = 0; i < 0; ++i) pad[0] = 0; } };
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
};
class ModelExport {
public:
    int pad[4];
};

class ObjectBlueprint : public Multithreading::SynchSafePointerList<ObjectBlueprint>, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::wstring name8;
    std::vector<std::wstring> meshNames;
    std::vector<Multithreading::SynchSafePointer> meshes;
    ObjectNodeBlueprint* rootNodeBlueprint;
    int pad48[1];
    std::wstring faceFxActorName;
    int pad68[6];
    std::vector<ModelExport> exports;
    int pad90[8];
    std::wstring remoteMaterialDecal;
    int padCC[13];
    Tail7 tail;
    ListHolder field104;
};
}

// FUNCTION: 0x00567E90
GraphicsStructures::ObjectBlueprint::~ObjectBlueprint()
{
    delete rootNodeBlueprint;
    ((std::list<int>*)&field104)->~list();
}
