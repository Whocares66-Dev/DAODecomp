#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* s) const;
};
}

namespace EC { class ChunkManager; }
class IRoomLayout;
namespace Graphics {
class ISceneInstance {
public:
    void RemoveLayoutObjects(IRoomLayout* roomLayout);
};
}

namespace ECResMan {
class ResMan {
public:
    int GetRimLoadState(void* name);
    bool LoadRim(void* name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* Manager();
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Unload(EC::ChunkManager* owner, bool flag);
    char pad0[0x264 - 4];
    int loadState;
    char pad1[0x298 - 0x268];
    int field298;
    char pad2[4];
    int field2A0;
    void BuildVisibilityMasks(int* p);
};

namespace EC {
class CExteriorChunk : public IRoomLayout {
public:
    virtual ~CExteriorChunk();
    virtual void vf04();
    virtual void vf08();
    void LoadRml(ChunkManager* parent);
    void BuildTreeForests(ChunkManager* chunkManager);
};

class ChunkManager {
public:
    virtual ~ChunkManager();
    char pad0[0x42C - 4];
    std::wstring layoutName;
    char pad1[0x4E0 - (0x42C + 0x1C)];
    Graphics::ISceneInstance* scene4E0;
    char pad2[0x530 - 0x4E4];
    IRoomLayout* layoutChunk;
    CExteriorChunk* NewExteriorChunk(int id, int cellIndex, void* name);
    void LoadLayoutChunk();
};
}

// FUNCTION: 0x005C82C0
void EC::ChunkManager::LoadLayoutChunk()
{
    if (layoutChunk != 0) {
        layoutChunk->Unload(this, false);
        scene4E0->RemoveLayoutObjects(layoutChunk);
        if (layoutChunk != 0) {
            delete layoutChunk;
        }
        layoutChunk = 0;
    }
    std::wstring* name = &layoutName;
    CExteriorChunk* p = NewExteriorChunk(-3, -1, name);
    if (p != 0) {
        std::wstring s = *name + L".rim";
        int st = ECResMan::Manager()->GetRimLoadState(&s);
        int c, d;
        if (st == 2 ? true : (d = p->field2A0, c = p->field298, ECResMan::Manager()->LoadRim(&s, true, 0, 0, -1, c, d))) {
            p->LoadRml(this);
            p->BuildTreeForests(this);
            if (p->loadState != 3) {
                layoutChunk = p;
                p->BuildVisibilityMasks(0);
            } else {
                delete p;
                return;
            }
        } else {
            delete p;
            return;
        }
    }
}
