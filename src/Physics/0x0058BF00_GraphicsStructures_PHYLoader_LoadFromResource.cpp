// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x0058BDD0 LoadPHY cannot be right as a bare name: it is a thiscall member of GraphicsStructures::PHYLoader (mov ecx,esi; ret 0xc), so the library should say GraphicsStructures::PHYLoader::LoadPHY. Bytes: 0 of 183 differ (score 4 is only the name reference). Key to the match: Find is a static member returning Resources BY VALUE (hidden return pointer = &res = the arg slot), called as `Resources res = Resources::Find(name, DAT_00af046c);`; the EH state store after the call then falls out naturally. Previous by-value-param model was wrong.
namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

extern int DAT_00af046c;

class Resources {
public:
    void* handle;
    static Resources Find(const void* key, int flags);
    int Size();
    void* Data();
    void Release();
    ~Resources() { Release(); }
};

namespace GraphicsStructures {
class PHYLoaderPart {
public:
    virtual ~PHYLoaderPart() {}
};

class PHYLoader {
public:
    PHYLoaderPart* part;
    Multithreading::SynchSafePointer<int> sync;
    bool LoadFromResource(const void* name, int unused);
    bool LoadPHY(void* data, unsigned size, int unused);
    ~PHYLoader();
};
}

using GraphicsStructures::PHYLoader;

// FUNCTION: 0x0058BF00
bool PHYLoader::LoadFromResource(const void* name, int unused) {
    Resources res = Resources::Find(name, DAT_00af046c);
    if (res.handle != 0) {
        return LoadPHY(res.Data(), res.Size(), unused);
    }
    return false;
}
