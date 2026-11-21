struct Dest;
struct Entry { float x, y; int color; };
struct Color { char flag; char pad[3]; unsigned value; char rest[32]; };
struct Renderer {
 virtual void f0();
 virtual void Set(void*, float, float, int);
 virtual void f8();
 virtual void fC();
 virtual void SetColor(void*, unsigned);
 virtual void SetOther(void*, unsigned);
};
struct Format { int unk0; int stride; Renderer* renderer; };
struct ArrayData { int unk0, unk4; char* data; Format* format; void FUN_009E33E0(unsigned); };
// The unnamed resize helper consumes ecx and one stack argument; edx is unused.
class Owner {
public:
 unsigned count; char pad4[8]; Entry** chunks; char pad10[0x74]; Color* colors; int colorCount; char pad8c[4]; unsigned color;
 void Fill(void*, Dest*);
 bool FUN_009EC010(ArrayData*, Dest*, float);
};
// Builds scaled entries and assigns their colors before filling the destination.
// FUNCTION: 0x009EC010
bool Owner::FUN_009EC010(ArrayData* array, Dest* out, float scale) {
 array->FUN_009E33E0(count);
 int n = colors ? colorCount : 0;
 for (unsigned i = 0; i < count; ++i) {
  Entry* e = &chunks[i >> 6][i & 63];
  float y = e->y * scale;
  char* p = array->data + array->format->stride * i;
  Renderer* r = array->format->renderer;
  r->Set(p, scale * e->x, y, 0);
  int c = e->color;
  if (c == -1) r->SetOther(p, color);
  else {
   c &= 0xbfffffff;
   if (c >= n) r->SetColor(p, -1);
   else if (!colors[c].flag) {
    unsigned v = colors[c].value;
    unsigned char* b = (unsigned char*)&v;
    unsigned original = v; b[0] = (unsigned char)(original >> 16); b[2] = (unsigned char)original;
    r->SetColor(p, v);
   }
   r->SetOther(p, color | 0xff000000);
  }
 }
 Fill(array, out);
 return true;
}



