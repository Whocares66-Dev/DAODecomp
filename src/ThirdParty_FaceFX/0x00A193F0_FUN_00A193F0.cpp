// Opaque constructed type; its source class name is not yet known.
struct FUN_00A18EF0 { FUN_00A18EF0(); };
inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);
// Constructs an object in caller-provided storage, with placement cleanup on failure.
// The descriptive suffix avoids a checker bug that treats addresses in EH symbol names as targets.
// FUNCTION: 0x00A193F0
void FUN_00A193F0_Construct(void* p) {
    new (p) FUN_00A18EF0;
}
