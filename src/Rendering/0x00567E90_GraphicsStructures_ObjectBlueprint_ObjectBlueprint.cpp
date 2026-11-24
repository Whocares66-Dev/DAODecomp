// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
// The list header supplies its own minimal vector and base layout.
// Keep its vector view distinct from the owning vectors used below.
#define vector ListVector
#include "Multithreading/SynchSafePointerList.h"
#undef vector

// Use the base header's owning vector without redeclaring the list's base or mutex.
#define Multithreading SynchListBaseDetail
// ObjectBlueprint's vector cleanups participate in destructor unwinding.
#define throw()
#include "Multithreading/SynchSafePointerListBase.h"
#undef throw
#undef Multithreading
#include "Graphics/IMemoryFootprint.h"

namespace std {
template<class T> struct list { ~list(); int pad[4]; };
struct wstring {
    int pad[7];
    wstring(const wchar_t*);
    ~wstring();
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
    std::vector<Multithreading::SynchSafePointer<Mesh> > meshes;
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
