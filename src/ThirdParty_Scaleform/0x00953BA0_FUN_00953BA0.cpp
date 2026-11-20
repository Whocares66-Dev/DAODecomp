struct GFxReleaseObject;
struct GFxReleaseVTable {
    void* unk0;
    void (__fastcall *release)(GFxReleaseObject*, int);
};
struct GFxReleaseObject {
    int unk0;
    int unk4;
    GFxReleaseVTable* unk8;
};
struct GFxReleasePtr {
    GFxReleaseObject* ptr;
    ~GFxReleasePtr() throw() { if (ptr) ptr->unk8->release(ptr, 0); }
};
class GFxLoadQueueEntryMT {
public:
    virtual ~GFxLoadQueueEntryMT() throw();
    int pad4[4];
};
class GFxLoadQueueEntryMT_LoadMovie : public GFxLoadQueueEntryMT {
public:
    GFxReleasePtr unk14;
    GFxReleasePtr unk18;
    int unk1C;
    GFxReleasePtr unk20;
    virtual ~GFxLoadQueueEntryMT_LoadMovie() throw();
};
// Releases three retained objects and destroys the load queue entry.
// FUNCTION: 0x00953BA0
GFxLoadQueueEntryMT_LoadMovie::~GFxLoadQueueEntryMT_LoadMovie() throw() {
}

