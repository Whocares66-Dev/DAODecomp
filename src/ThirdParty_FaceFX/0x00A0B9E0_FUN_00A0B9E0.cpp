int FUN_00A0B7E0(unsigned int);
struct Entry { float a, b, c, d, e, f, g, h; int unk20, unk24, unk28; char unk2c; char pad[3]; };
typedef struct {
 char pad[0x38]; Entry* entries; int unk3c; unsigned count;
 void FUN_00A0B9E0(int, float, float, int, float, float);
} Object;
// Initializes each entry with the supplied timing and mode values.
// FUNCTION: 0x00A0B9E0
void Object::FUN_00A0B9E0(int mode, float p2, float p3, int p4, float p5, float p6) {
 unsigned n = count;
 if (n > 0) {
  int v = FUN_00A0B7E0(mode);
  float zero = 0.0f;
  unsigned i = 0;
  do {
   entries[i].b = mode == 3 || mode == 4 || mode == 5 ? entries[i].a : entries[i].e;
   entries[i].c = p2; entries[i].d = p5;
   entries[i].f = zero == p3 ? zero : 1.0f / p3;
   entries[i].g = zero == p6 ? zero : 1.0f / p6;
   entries[i].h = 0.0; entries[i].unk24 = v; entries[i].unk28 = p4; entries[i].unk2c = 0;
   ++i;
  } while (--n);
 }
}



