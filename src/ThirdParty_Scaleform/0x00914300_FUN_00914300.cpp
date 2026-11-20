class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); };
class GFxTask : public GRefCountBaseImpl { public: int unk8[5]; virtual ~GFxTask() throw() {} };
class GFxLoaderTask;
struct UnkOwner;
struct UnkVTable { void* unk0; void (__fastcall *release)(UnkOwner*, int); };

struct UnkOwner { int unk0[2]; UnkVTable* unk8; int unkC[12]; struct { void FUN_00913590(GFxLoaderTask*); } *unk3C; };
class GFxLoaderTask : public GFxTask { public: UnkOwner* unk18; virtual ~GFxLoaderTask() throw(); };
// Removes the task from its manager and releases its owner.
// FUNCTION: 0x00914300
GFxLoaderTask::~GFxLoaderTask() throw() {
    unk18->unk3C->FUN_00913590(this);
    if (unk18) unk18->unk8->release(unk18, 0);
}


