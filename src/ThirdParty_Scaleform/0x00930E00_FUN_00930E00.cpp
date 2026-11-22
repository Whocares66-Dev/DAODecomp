__forceinline unsigned calc(unsigned v, unsigned limit, unsigned a, unsigned b) { return (v < limit) ? a : a + 1; }
extern unsigned DAT_00C18308[];
__forceinline unsigned bitindex(unsigned v) {
  if (v < 0x8000u) {
    if (v < 0x80u) {
      if (v < 0x8u) {
        if (v < 0x2u) {
          return calc(v, 0x1u, 0, 1);
        } else {
          return calc(v, 0x4u, 2, 3);
        }
      } else {
        if (v < 0x20u) {
          return calc(v, 0x10u, 4, 5);
        } else {
          return calc(v, 0x40u, 6, 7);
        }
      }
    } else {
      if (v < 0x800u) {
        if (v < 0x200u) {
          return calc(v, 0x100u, 8, 9);
        } else {
          return calc(v, 0x400u, 10, 11);
        }
      } else {
        if (v < 0x2000u) {
          return calc(v, 0x1000u, 12, 13);
        } else {
          return calc(v, 0x4000u, 14, 15);
        }
      }
    }
  } else {
    if (v < 0x800000u) {
      if (v < 0x80000u) {
        if (v < 0x20000u) {
          return calc(v, 0x10000u, 16, 17);
        } else {
          return calc(v, 0x40000u, 18, 19);
        }
      } else {
        if (v < 0x200000u) {
          return calc(v, 0x100000u, 20, 21);
        } else {
          return calc(v, 0x400000u, 22, 23);
        }
      }
    } else {
      if (v < 0x8000000u) {
        if (v < 0x2000000u) {
          return calc(v, 0x1000000u, 24, 25);
        } else {
          return calc(v, 0x4000000u, 26, 27);
        }
      } else {
        if (v < 0x20000000u) {
          return calc(v, 0x10000000u, 28, 29);
        } else {
          if (v < 0x40000000u) return 30;
          return calc(v, 0x80000000u, 31, 32);
        }
      }
    }
  }
}
// Maps a value to a table index and returns the corresponding code.
// FUNCTION: 0x00930E00
unsigned __fastcall FUN_00930E00(unsigned *p) {
 unsigned v = *p;
 if (v <= 0x40000) v = (unsigned char)bitindex(v);
 else { v -= 0x80000; for (unsigned i = 0; i < 20; ++i) ++v; }
 if (v - 1 <= 28) return DAT_00C18308[v];
 return 0x25;
}
