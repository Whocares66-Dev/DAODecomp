namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Element { virtual void f0(); virtual void f1(); virtual Element* f2(); };
struct Storage { Element** items; Element* local[32]; void* FUN_00416E40(Element** source, unsigned count); };
// Copies virtual results into inline or allocated storage.
// FUNCTION: 0x00416E40
void* Storage::FUN_00416E40(Element** source, unsigned count) {
    items = count > 32 ? (Element**)GMemory::Alloc(count * 4) : local;
    for (unsigned i = 0; i < count; ++i) items[i] = source[i]->f2();
    return this;
}
