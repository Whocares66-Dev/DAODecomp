// Candidate for 0x0071A060 CCCreatureStats::ClassHasMana. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
    void __fastcall GetByte_0xC(void* p);
}

class CCCreatureStats {
public:
    char pad0[0x6c];
    void ClassHasMana();
};

// FUNCTION: 0x0071A060
void CCCreatureStats::ClassHasMana() {
    Stub::GetByte_0xC((void*)((char*)this + 0x6c));
}
