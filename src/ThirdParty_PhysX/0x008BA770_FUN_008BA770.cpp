namespace NXU {
const char *fstring(float f, int flag);
struct SchemaBlock {
  char pad0[0x28];
  int depth;
  static void add(SchemaBlock *b, int attr, const char *fmt, ...);
  __forceinline void Indent(int n) {
    for (int i = 0; i < n; i++)
      add(this, 0, "  ");
  }
  // Writes a 3-float vector as an XML attribute or element.
  void FUN_008BA770(const float *v, const char *name, bool attr);
};
} // namespace NXU

// FUNCTION: 0x008BA770
void NXU::SchemaBlock::FUN_008BA770(const float *v, const char *name,
                                    bool attr) {
  if (attr) {
    add(this, 1, " %s=\"%s %s %s\"", name, fstring(v[0], 0), fstring(v[1], 0),
        fstring(v[2], 0));
    return;
  }
  Indent(depth + 1);
  add(this, 0, "<%s>%s %s %s</%s>\r\n", name, fstring(v[0], 0),
      fstring(v[1], 0), fstring(v[2], 0), name);
}
