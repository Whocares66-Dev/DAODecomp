struct Point { unsigned x, y, flags; };
struct S {
  void FUN_009E2E10(unsigned index, const Point* point);
  void FUN_009E2FD0(unsigned a, unsigned b);
};
// Recursively processes dependent entries in a Scaleform tree.
// FUNCTION: 0x009E2FD0
void S::FUN_009E2FD0(unsigned a, unsigned b) {
  unsigned* node = (unsigned*)(*(int*)((char*)this + 0x5c) + (a >> 8) * 4);
  node = (unsigned*)(*node + (a & 0xff) * 0x1c);
  while (node[2] >= *(unsigned*)((char*)this + 0xc)) {
    if (node[3] < *(unsigned*)((char*)this + 0x10)) return;
    unsigned* p;
    while (true) {
      if (b >= *(unsigned*)((char*)this + 0x14)) return;
      int base = *(int*)((char*)this + 0x20);
      p = (unsigned*)(*(int*)(base + (b >> 8) * 4) + (b & 0xff) * 0xc);
      if ((p[2] & 0x80000000) == 0 && p[0] <= node[2] && p[1] <= node[3]) break;
      ++b;
    }
    FUN_009E2E10(a, (const Point*)p);
    p[2] |= 0x80000000;
    ++*(unsigned*)((char*)this + 8);
    FUN_009E2FD0(node[5], b);
    a = node[6];
    node = (unsigned*)(*(int*)((char*)this + 0x5c) + (a >> 8) * 4);
    node = (unsigned*)(*node + (a & 0xff) * 0x1c);
  }
}
