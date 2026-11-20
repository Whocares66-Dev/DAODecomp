namespace GMemory { void __stdcall Free(void*); }
typedef struct { volatile unsigned a,b,c,d,e,f,g; void* mem; unsigned h; volatile unsigned word; } Data;
// Clears fields and releases the owned allocation when its flags permit.
// FUNCTION: 0x00419CF0
void __fastcall FUN_00419CF0(Data* p) {
 p->a=0; p->d=0; p->c=0; p->b=0; p->e=0; p->f=0; p->g=1;
 unsigned v=p->word; unsigned flags=v >> 30; p->h=0;
 if (!flags || (!((unsigned char)(flags >> 1) & 1) || (v & 0x3fffffff) <= 0) && !(flags & 1)) {
  p->word=v & 0xc0000000;
  if (p->mem) GMemory::Free(p->mem);
  p->mem=0;
 }
}

