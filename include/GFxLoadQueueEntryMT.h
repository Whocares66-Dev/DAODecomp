#pragma once
class EntryData { public: void Cleanup(); };
namespace GMemory { void __stdcall Free(void* ptr); }
class GNewOverrideBase {};
class GFxLoadQueueEntryMT : public GNewOverrideBase {
public:
    GFxLoadQueueEntryMT(EntryData* a, int b);
    virtual ~GFxLoadQueueEntryMT();
    virtual void vf04() = 0;
    virtual void vf08();
    GFxLoadQueueEntryMT* vfunction1(unsigned char flags);
    int unk4;
    int unk8;
    int unkC;
    EntryData* unk10;
};

