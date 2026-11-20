struct Entry { unsigned a,b,c,d; int e; unsigned f,g; };
struct Out { unsigned a,b; int c; };
class Unnamed { public: unsigned count, capacity, unk8; Out** pages; void FUN_00979670(unsigned index); };
// Copies live entries into the compact array.
// FUNCTION: 0x009E2F20
void __fastcall FUN_009E2F20(char* self) {
 unsigned i=0;
 if (i < *(unsigned*)(self+0x50)) do {
  Entry* e = (*(Entry***)(self+0x5c))[i >> 8] + (i & 255);
  if (e->e != -1) {
   Out value = {e->a,e->b,e->e};
   Unnamed* out=(Unnamed*)(self+0x28);
   unsigned page=out->count >> 8;
   if (page >= out->capacity) out->FUN_00979670(page);
   out->pages[page][out->count & 255]=value;
   ++out->count;
  }
  ++i;
 } while (i<*(unsigned*)(self+0x50));
}

