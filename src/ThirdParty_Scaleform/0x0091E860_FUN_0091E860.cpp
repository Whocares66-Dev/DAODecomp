// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): 0 bytes differ; checker incorrectly reads FUN_00917220 in the already-matched callee class name as its target address instead of FUN_00917640. NAME: 0x00917640 empty library name cannot be checked correctly because the accepted declaration FUN_00917220::FUN_00917640 triggers the placeholder address regex on the class first.
#include <string.h>
struct FUN_00917220 { unsigned char* current; unsigned remaining; void* FUN_00917640(unsigned); };
__forceinline void* alloc(FUN_00917220* pool, unsigned size) { size = (size + 3) & ~3; if (size <= pool->remaining) { void* p = pool->current; pool->current += size; pool->remaining -= size; return p; } return pool->FUN_00917640(size); }
struct FUN_009362F0_State { void* data; unsigned count; unsigned state; void Clear(); };
struct FUN_0091E860_Context { char pad[0x28]; char* arena; FUN_009362F0_State* FUN_0091E860(FUN_009362F0_State*, FUN_009362F0_State*); };
// Copies the state buffer into arena storage and clears the source.
// FUNCTION: 0x0091E860
FUN_009362F0_State* FUN_0091E860_Context::FUN_0091E860(FUN_009362F0_State* out, FUN_009362F0_State* src) {
    unsigned n = src->count;
    out->data = 0;
    out->count = 0;
    if (n) {
        FUN_00917220* pool = (FUN_00917220*)(arena + 0x10);
        unsigned bytes = n * 4;
        void* p = alloc(pool, bytes);
        out->data = p;
        if (p) { memcpy(p, src->data, bytes); out->count = src->count; }
        src->Clear();
    }
    return out;
}
