namespace GMemory { void __stdcall Free(void* ptr); }
class EntryData { public: void Cleanup(); };
class GFxLoadQueueEntryMT {
public:
    char pad0[0xC];
    EntryData* unk10;
    virtual ~GFxLoadQueueEntryMT();
};

// FUNCTION: 0x00953A10
GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT() {
    EntryData* ptr = unk10;
    if (ptr) {
        ptr->Cleanup();
        GMemory::Free(ptr);
    }
}
