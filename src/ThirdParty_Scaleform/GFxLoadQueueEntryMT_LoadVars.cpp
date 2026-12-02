#include "GFxLoadStates.h"
#include "GRefCountAlloc.h"
#include "GFxLoadQueueEntryMT_LoadVars.h"

struct GFxLoadQueueEntryMTLoadVarsRCPtr
{
    int *p;
};

int **__fastcall FUN_0090F280(int **);

struct GFxLoadQueueEntryMTLoadVarsScaleformObject
{
    bool FUN_0094F7C0(GFxLoadQueueEntryMTLoadVarsRCPtr *, int *, unsigned char *);
};

void FUN_00955E30();

// From src/ThirdParty_Scaleform/0x00953BF0_FUN_00953BF0.cpp
// FUNCTION: 0x00953BF0
GFxLoadQueueEntryMT_LoadVars::GFxLoadQueueEntryMT_LoadVars(LoadRequest *entry, GFxMovieRoot *movie) throw()
    : GFxLoadQueueEntryMT(entry, movie)
{
    GFxLoadStates *loadStates = static_cast<GFxLoadStates *>(GRefCountAlloc(sizeof(GFxLoadStates), GMemory::Alloc));
    if (loadStates)
    {
        GRefCountBaseImpl *loader = root->unk28->unk14;
        loadStates = ::new (loadStates) GFxLoadStates((GFxLoaderImpl *)loader, (GFxSharedState *)root->vf00(), 0);
    }
    else
    {
        loadStates = 0;
    }
    states.Attach(loadStates);
    RefData path;
    root->FUN_0094E4C0(&path);

    GFxLoadVarsTask *memory = static_cast<GFxLoadVarsTask *>(GRefCountAlloc(sizeof(GFxLoadVarsTask), GMemory::Alloc));
    GFxLoadVarsTask *loadTask = memory ? ::new (memory) GFxLoadVarsTask(states, &path, &entry->url) : 0;
    task.Attach(loadTask);
    TaskState *manager = root->GetTaskManager();
    manager->Submit(task.p);
    manager->pRefCountImpl->pRelease(manager, 0);
}

// From src/ThirdParty_Scaleform/0x00953D20_FUN_00953D20.cpp
// FUNCTION: 0x00953D20
GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars() throw()
{
}

// From src/ThirdParty_Scaleform/0x009552E0_FUN_009552E0.cpp
// FUNCTION: 0x009552E0
GFxLoadQueueEntryMT_LoadVars *GFxLoadQueueEntryMT_LoadVars::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x00956590_FUN_00956590.cpp
// FUNCTION: 0x00956590
bool GFxLoadQueueEntryMT_LoadVars::Run()
{
    GFxLoadQueueEntryMTLoadVarsRCPtr source;
    int value;
    unsigned char flag;
    FUN_0090F280(&source.p);
    GFxLoadQueueEntryMTLoadVarsScaleformObject *object = (GFxLoadQueueEntryMTLoadVarsScaleformObject *)task.p;
    if (!object->FUN_0094F7C0(&source, &value, &flag))
    {
        int *p = source.p;
        if (!(InterlockedExchangeAdd((LONG *)(p + 2), -1) - 1))
            GMemory::Free(p);
        return false;
    }
    if (!flag && ((GASValue *)((char *)request + 0x2c))->type == 6)
        ((GASValue *)((char *)request + 0x2c))->FUN_00983360();
    ((void(__thiscall *)(void *, void *, void *, GFxLoadQueueEntryMTLoadVarsRCPtr *, int))FUN_00955E30)(
        root, request, states.p, &source, value);
    int *p = source.p;
    if (!(InterlockedExchangeAdd((LONG *)(p + 2), -1) - 1))
        GMemory::Free(p);
    return true;
}
