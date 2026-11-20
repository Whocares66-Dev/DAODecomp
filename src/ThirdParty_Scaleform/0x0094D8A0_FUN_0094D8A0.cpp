namespace GMemory { void* __stdcall Alloc(unsigned int size); }
struct Blob44 { unsigned words[11]; void* operator new(unsigned n) { return GMemory::Alloc(n); } };
struct UnknownObject { int pad0[0x2bb]; Blob44* data; void FUN_0094D8A0(const Blob44& source); };
// Copies a 44-byte value into the stored allocation, allocating it if needed.
// FUNCTION: 0x0094D8A0
void UnknownObject::FUN_0094D8A0(const Blob44& source) {
    if (!data) data = new Blob44(source);
    else *data = source;
}

