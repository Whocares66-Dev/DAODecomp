namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct RefThing {
 int pad[3]; int* unkC;
 int* FUN_00419080();
};
// Allocates a reference counter if absent, then increments it.
// FUNCTION: 0x00419080
int* RefThing::FUN_00419080() {
 if (!unkC) {
  int* p = (int*)GMemory::Alloc(8);
  if (p) { *p = 1; *((char*)p + 4) = 1; } else p = 0;
  unkC = p;
  if (!unkC) return 0;
 }
 ++*unkC;
 return unkC;
}
