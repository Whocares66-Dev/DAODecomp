struct WaitHandle { void FUN_004182E0(); };
class GWaitCondition {
public:
    int unk0;
    int unk4;
    ~GWaitCondition() throw();
};
namespace GMemory { void __stdcall Free(void* ptr); }

// FUNCTION: 0x00418710
GWaitCondition::~GWaitCondition() throw() {
    void* ptr = (void*)unk0;
    if (ptr) {
        ((WaitHandle*)ptr)->FUN_004182E0();
        GMemory::Free(ptr);
    }
}
