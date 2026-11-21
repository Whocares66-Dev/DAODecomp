struct Input { char pad[0x20]; float scale; };
struct Result { float controlX, controlY, endX, endY; bool curved; };
struct Stream { int unk0; unsigned pos, end; int x,y,unk14; unsigned unk18; short* unk1C; int* unk20; float scale; void FUN_00945AF0(Result*, bool); };
struct Point { float x,y; };
struct ArrayData { unsigned size, capacity, unk8; Point** pages; void FUN_00947070(unsigned); };
struct Count { int unk0, count; };
struct Object { char pad[8]; ArrayData points; char pad18[0x18]; Count* count; void FUN_009D6050(int,int,int,float,float); void FUN_009D63C0(float,float,float,float); };
struct GFx_PackedReader { int unk0; unsigned char* data; void FUN_00946C10(unsigned*,unsigned*,unsigned*); void FUN_00946CB0(Stream*); void FUN_0094A320(Object*); };
Stream* __fastcall FUN_00946AB0(Stream*, void*, GFx_PackedReader*);
void GFx_PackedReader::FUN_00946C10(unsigned* a, unsigned* b, unsigned* c)
{
    unsigned char* p = data;
    unsigned char t = *p;
    if ((t & 1) == 0 && (t & 6) != 2) {
        if ((t & 7) != 0) {
            if ((t & 6) == 4) {
                unsigned short* w = (unsigned short*)((unsigned)(p + 2) & ~1u);
                *a = *w++;
                *b = *w++;
                *c = *w;
                return;
            }
            unsigned* d = (unsigned*)((unsigned)(p + 4) & ~3u);
            *a = *d++;
            *b = *d++;
            *c = *d;
        }
    } else {
        *a = *++p;
        *b = *++p;
        *c = *++p;
    }
}

// Reads a packed path and appends its edges to the output.
// FUNCTION: 0x0094A320
void GFx_PackedReader::FUN_0094A320(Object* out) {
 Stream s;
 ((Stream* (__thiscall *)(Stream*, GFx_PackedReader*))FUN_00946AB0)(&s, this);
 Point p;
 { unsigned a,b,c;
 FUN_00946C10(&a,&b,&c);
 out->FUN_009D6050(a-1,b-1,c-1,s.x*s.scale,s.y*s.scale); }
 while(s.pos < s.end) {
  Result r;
  s.FUN_00945AF0(&r,false);
  if(r.curved) out->FUN_009D63C0(r.controlX,r.controlY,r.endX,r.endY);
  else {
   p.x = r.endX; p.y = r.endY;
   ArrayData* arr=&out->points;
   unsigned page=arr->size >> 8;
   if(page>=arr->capacity) arr->FUN_00947070(page);
   arr->pages[page][arr->size & 255]=p;
   ++arr->size;
   ++out->count->count;
  }
 }
 FUN_00946CB0(&s);
}

