class GFxLoadQueueEntryMT {
public:
    virtual ~GFxLoadQueueEntryMT();
    int unk04[4];
};
struct GFxReleaseTarget;
struct GFxReleaseVTable {
    void* unk00;
    void (__fastcall *unk04)(GFxReleaseTarget*, int);
};
struct GFxReleaseTarget {
    int unk00[2];
    GFxReleaseVTable* unk08;
};
struct GFxReleasePtr {
    GFxReleaseTarget* ptr;
    ~GFxReleasePtr() throw() { if (ptr) ptr->unk08->unk04(ptr, 0); }
};
class GFxLoadQueueEntryMT_LoadVars : public GFxLoadQueueEntryMT {
public:
    GFxReleasePtr unk14, unk18;
    virtual ~GFxLoadQueueEntryMT_LoadVars();
};
// Releases the two stored objects and destroys the base entry.
// FUNCTION: 0x00953D20
GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars() {}

