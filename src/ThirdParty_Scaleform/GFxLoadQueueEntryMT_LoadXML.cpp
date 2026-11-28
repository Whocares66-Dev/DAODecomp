#include "GFxLoadStates.h"
#include "GRefCountAlloc.h"
#include "GFxLoadQueueEntryMT_LoadXML.h"

struct Sink;

struct SinkVtbl
{
    void *f0;
    void *f1;
    void(__thiscall *f2)(Sink *, int, int);
};

struct Sink
{
    SinkVtbl *vtbl;
};

struct Provider
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int v23();
};

struct Holder
{
    char pad[0x24];
    Provider *provider;
};

struct Sub
{
    int FUN_00983120(int a);
};

struct Data
{
    char pad[0x3c];
    Sub sub;
    char padx[0xc];
    Sink *sink;
    char pad2[0x64 - 0x50];
    char flag;
};

struct Req
{
    int unk0;
};

bool __fastcall FUN_0094FA40(Req *self);

// From src/ThirdParty_Scaleform/0x0094F8B0_FUN_0094F8B0.cpp
// FUNCTION: 0x0094F8B0
bool GFxLoadQueueEntryMT_LoadXML::Run()
{
    if (!data->flag)
    {
        if (!FUN_0094FA40((Req *)task.p))
            return false;
        int v = holder->provider->v23();
        Sink *s = data->sink;
        void(__thiscall * *fn)(Sink *, int, int) = &s->vtbl->f2;
        (*fn)(s, v, data->sub.FUN_00983120(v));
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x00953D60_FUN_00953D60.cpp
// FUNCTION: 0x00953D60
GFxLoadQueueEntryMT_LoadXML::GFxLoadQueueEntryMT_LoadXML(LoadRequest *entry, GFxMovieRoot *movie) throw()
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

    GFxLoadXMLTask *memory = static_cast<GFxLoadXMLTask *>(GRefCountAlloc(sizeof(GFxLoadXMLTask), GMemory::Alloc));
    GFxLoadXMLTask *loadTask = memory ? ConstructXMLTask(memory, entry, states, path) : 0;
    task.Attach(loadTask);
    TaskState *manager = root->GetTaskManager();
    manager->Submit(task.p);
    manager->pRefCountImpl->pRelease(manager, 0);
}

// From src/ThirdParty_Scaleform/0x00953EB0_FUN_00953EB0.cpp
// FUNCTION: 0x00953EB0
GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML() throw()
{
}

// From src/ThirdParty_Scaleform/0x00955300_FUN_00955300.cpp
// FUNCTION: 0x00955300
GFxLoadQueueEntryMT_LoadXML *GFxLoadQueueEntryMT_LoadXML::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}
