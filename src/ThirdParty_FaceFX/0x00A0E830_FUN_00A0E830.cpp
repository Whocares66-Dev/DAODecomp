// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: 0 bytes differ across all 99 bytes, EH handler code also matches; only 2 false reference-name errors remain at function +0x3 and auxiliary handler +0x12. Breakthrough: two null owning Guard locals declared AFTER FxAlloc retain EH registration without state stores or live cleanup; giving Guard size 8 produces exactly sub esp,8 and the original epilogue. Single guard removes frame; size4 guards give97 bytes; composite Pair outlines destructor. Tested placement new, custom placement delete, sized delete, constructors defined late, throwing/nonthrowing cleanup, return-by-value guard, and try/catch: no improvement until two post-allocation guards. TOOL BUG: tools/daodb.py names_agree searches for embedded FUN_00A0E830 in compiler-generated __ehhandler and __ehfuncinfo symbols and incorrectly requires their addresses to equal 0x00A0E830, rejecting actual unnamed addresses 0x00AC85E1 and 0x00BE3E40. Needs exemption for generated EH symbols, not a fabricated function name. Candidate is byte-identical pending checker fix.
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void FxFree(void*);
} }

extern int* DAT_00C4BD64;

// Stand-in for a temporary owning allocation. Two temporary lifetimes retain
// the original EH frame even though their null-pointer cleanup is eliminated.
struct Guard {
    void* p;
    int unk4;
    Guard() : p(0) {}
    ~Guard() { if (p) OC3Ent::Face::FxFree(p); }
};

// Lazily allocates and initializes three words.
// FUNCTION: 0x00A0E830
void FUN_00A0E830()
{
    if (!DAT_00C4BD64) {
        int* q = (int*)OC3Ent::Face::FxAlloc(12);
        DAT_00C4BD64 = q;
        Guard a, b;
        if (q) {
            q[0] = 0;
            q[1] = 0;
            q[2] = 0;
        }
    }
}
