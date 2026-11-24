#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
static struct {
 int unk0; int count; unsigned capacity; void** pages; int growBy;
 // Allocates a page at the requested index, growing the pointer table if needed.
 // FUNCTION: 0x009E4BD0
 __declspec(noinline) void FUN_009E4BD0(unsigned index) {
  if (index >= capacity) {
   unsigned newCap = growBy + capacity;
   void** newPages = (void**)GMemory::Alloc(newCap * sizeof(void*));
   if (pages) { memcpy(newPages, pages, count * 4); if (pages) GMemory::Free(pages); }
   capacity += growBy; pages = newPages;
  }
  pages[index] = GMemory::Alloc(0x2000); count++;
 }
} instance;
void use(unsigned i) { instance.FUN_009E4BD0(i); }
