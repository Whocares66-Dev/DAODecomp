// Opaque constructed type; its source class name is not yet known.
struct FUN_00A1B7E0 { FUN_00A1B7E0(); };
inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);
// Constructs an object in caller-provided storage, with placement cleanup on failure.
// FUNCTION: 0x00A1B9C0
void FUN_00A1B9C0_Construct(void* p) {
    new (p) FUN_00A1B7E0;
}
