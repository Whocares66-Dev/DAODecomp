typedef void (__fastcall *ReleaseReference)(void*, int) throw();
struct Ref {
    void** ptr;
    ~Ref() throw() { if (ptr) ((ReleaseReference*)ptr[2])[1](ptr, 0); }
};
class GFxLoadQueueEntryMT {
public:
    char pad[0x10];
    virtual ~GFxLoadQueueEntryMT() throw();
};
class GFxLoadQueueEntryMT_LoadXML : public GFxLoadQueueEntryMT {
public:
    Ref unk14;
    Ref unk18;
    virtual ~GFxLoadQueueEntryMT_LoadXML() throw();
};
// Releases two references and destroys the load queue entry.
// FUNCTION: 0x00953EB0
GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML() throw() {}

