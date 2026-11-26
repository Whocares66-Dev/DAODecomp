#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Stub.h"
#include <windows.h>
#include "GFxMovieView.h"
#include "GuiMovieEntry.h"

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void ForwardEvent(void* x);
};
}

class GuiMovie;

struct GuiMovieVtbl {
    void (__thiscall *addRef)(void* self);
    void (__fastcall *release)(void* self, int zero);
};

class GuiMovie {
public:
    char pad0[8];
    GuiMovieVtbl* vt8;
};

class MovieRefPtr {
public:
    GuiMovie* p;
    __forceinline MovieRefPtr(GuiMovie* x) : p(x) {}
    ~MovieRefPtr();
};

class GuiMovieRef {
public:
    GuiMovie* movie;
    GuiMovieRef(MovieRefPtr m);
};

__forceinline MovieRefPtr::~MovieRefPtr() {
    if (p) p->vt8->release(p, 0);
}

extern unsigned int g_streamingThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Multithreading {
DWORD GetCurrentThreadId();
}

template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

struct CSpeedTreeAllocator;

extern CSpeedTreeAllocator g_speedTreeAllocator;

class CSpeedTreeRT {
public:
    static void SetAllocator(CSpeedTreeAllocator* allocator);
};

namespace GraphicsStructures {
class SpeedTreeLibrary {
public:
    int pad0[0x214 / 4];
    unsigned char flags : 1;
    unsigned char rest : 7;
    int pad1[(0x218 - 0x215) / 4 + 1];
    bool IsAcceptingTrees() const;
};
}

// From src/Rendering/0x00528060_Eclipse_IGraphicsInternal_ForwardToRenderers.cpp
// FUNCTION: 0x00528060
void Eclipse::IGraphicsInternal::ForwardToRenderers(void* x)
{
    if (renderer != 0)
        renderer->ForwardEvent(x);
    if (overlay60 != 0)
        overlay60->ForwardEvent(x);
}

// From src/Rendering/0x00528100_GuiMovieRef_GuiMovieRef.cpp
// FUNCTION: 0x00528100
GuiMovieRef::GuiMovieRef(MovieRefPtr m)
{
    if (m.p) m.p->vt8->addRef(m.p);
    movie = m.p;
}

// From src/Rendering/0x00528170_Eclipse_IGraphicsInternal_CreateModelNodeFromNames.cpp
// FUNCTION: 0x00528170
void* Eclipse::IGraphicsInternal::CreateModelNodeFromNames(void* names, void* a2, int a3, int a4, int a5)
{
    ECBase::ECDynArray<ECBase::ECString>* nameList = (ECBase::ECDynArray<ECBase::ECString>*)names;
    if (Stub::ReturnFalse()) {
        ECBase::ECString combined;
        for (unsigned int i = 0; i < nameList->size(); ++i) {
            combined = ((combined + L"[") + (*nameList)[i]) + L"] ";
        }
    }
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObjectDirect(
            names, a2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5);
    } else {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObject(
            names, *(const ECBase::ECString*)a2, a3, a4, a5);
    }
    return result;
}

// From src/Rendering/0x0052A370_GuiMovieEntry_GuiMovieEntry.cpp
// FUNCTION: 0x0052A370
GuiMovieEntry::GuiMovieEntry(GPtr<GFxMovieView> movie, int id, const Multithreading::SynchSafePointer<int>& reference)
    : first(movie), unk4(id), safePtr(reference)
{
}

// From src/Rendering/0x0052BF80_SpeedTree_SetAllocator.cpp
// FUNCTION: 0x0052BF80
namespace SpeedTree {
void SetAllocator()
{
    CSpeedTreeRT::SetAllocator(&g_speedTreeAllocator);
}
}

// From src/Rendering/0x0052BF90_GraphicsStructures_SpeedTreeLibrary_IsAcceptingTrees.cpp
// FUNCTION: 0x0052BF90
bool GraphicsStructures::SpeedTreeLibrary::IsAcceptingTrees() const {
    return flags;
}
