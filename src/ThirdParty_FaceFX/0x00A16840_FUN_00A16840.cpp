struct FUN_00A1C570 { FUN_00A1C570(); };
inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);
// Constructs an object in caller-provided storage.
// FUNCTION: 0x00A16840
void FUN_00A16840_Construct(void* p) { new (p) FUN_00A1C570; }
