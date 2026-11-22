// Candidate for 0x007121E0 GameModeExplore::RebuildDragSelection.

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unk3;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int size();
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& Checked(unsigned int n) { if (!(n < Count())) _invalid_parameter_noinfo(); return *(first+n); }
    void push_back(void* value);
    void FUN_005198D0(bool b);
    void ReserveIfAboveSize(unsigned int n);
};
}

namespace Graphics { class ICamera; class ISceneInstance { public: ICamera* GetCamera(); }; }

struct IntPair { int x, y; __forceinline IntPair(int a,int b) : x(a),y(b) {} };
enum InputId { INPUT_SHIFT = 0x31, INPUT_CURSOR = 0x2b };
class Input {
public:
    static Input* Get();
    bool IsDown(const InputId& key);
    IntPair AxisPair(const InputId& key);
};

__declspec(align(16)) class Rect {
public:
    int x, y, w, h;
    bool ContainsPointWithMargin(int* point, int marginX, int marginY);
};

class CCObject {
public:
    char pad0[0x120];
    float posX, posY, posZ;
    int ForScript_IsDead();
};

namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public:
 static T s_default; void Clear(bool); void ReserveIfAboveSize(unsigned int);
 __forceinline T& operator[](unsigned int i) { if (i < this->Count()) return this->Checked(i); return s_default; }
 ECDynArray(unsigned int n) : std::vector<T>(n) {}
}; }

class CCParty {
public:
    char pad0[0x234];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    bool IsSelected(unsigned int id);
};

class CCCreature : public CCObject {};
class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

namespace Eclipse { class IGraphicsInternal {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual Graphics::ISceneInstance* GetCurrentScene();
};

}
namespace Graphics { class ICamera {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void ProjectToScreenInt(float* pos, int* a, int* b, bool* hit);
};

}
extern CClientExoApp* g_clientExoApp;
extern Eclipse::IGraphicsInternal* g_graphics;

extern unsigned int ECBase_s_default;

__forceinline int Min(int a,int b) { return a < b ? a : b; }
__forceinline int Max(int a,int b) { return a > b ? a : b; }
class GameModeExplore {
public:
    static int s_dragSelectStart[2];
    static void __stdcall RebuildDragSelection(ECBase::ECDynArray<unsigned int>* list);
};

// FUNCTION: 0x007121E0
void __stdcall GameModeExplore::RebuildDragSelection(ECBase::ECDynArray<unsigned int>* list)
{
    int a, b;
    bool down = Input::Get()->IsDown(INPUT_SHIFT);
    ((ECBase::ECDynArray<unsigned int>*)list)->Clear(false);
    IntPair axis = Input::Get()->AxisPair(INPUT_CURSOR);

    IntPair minimum(Min(axis.x,s_dragSelectStart[0]), Min(axis.y,s_dragSelectStart[1]));
    IntPair maximum(Max(axis.x,s_dragSelectStart[0]), Max(axis.y,s_dragSelectStart[1]));
    int width = maximum.x - minimum.x;
    int height = maximum.y - minimum.y;
    Rect rect;
    rect.x = minimum.x;
    rect.y = minimum.y;
    rect.h = height;
    rect.w = width;

    if (g_clientExoApp->GetParty() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int>* ids = &party->activePartyIds;
        Graphics::ICamera* __restrict camera = g_graphics->GetCurrentScene()->GetCamera();
        ECBase::ECDynArray<void*> sel(0);
        sel.ReserveIfAboveSize(9);
        unsigned int i = 0;
        if (0 < ids->size()) {
            do {
                CCCreature* obj = g_clientExoApp->GetCreatureById((*ids)[i]);
                if (obj != 0) {
                    if (obj->ForScript_IsDead() == 0) {
                        float pos[4];
                        pos[0] = obj->posX;
                        pos[1] = obj->posY;
                        a = 0;
                        pos[2] = obj->posZ;
                        b = 0;
                        pos[3] = 1.0f;
                        bool hit;
                        camera->ProjectToScreenInt(pos, &a, &b, &hit);
                        int pt[2];
                        pt[0] = a;
                        pt[1] = b;
                        if ((hit && rect.ContainsPointWithMargin(pt, 0, 0)) ||
                            (down && party->IsSelected((*ids)[i]))) {
                            ((std::vector<unsigned int>*)list)->push_back(&(*ids)[i]);
                        }
                    }
                }
                ++i;
            } while (i < ids->size());
        }
    }
}

