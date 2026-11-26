// Opaque constructed type; its source class name is not yet known.
struct FUN_00A0E4D0 { FUN_00A0E4D0(); };

inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);

// Constructs an unnamed FaceFX object in caller-provided storage with placement cleanup on failure.
// FUNCTION: 0x00A0E6C0
void FUN_00A0E6C0_Construct(void* p) {
    new (p) FUN_00A0E4D0;
}
