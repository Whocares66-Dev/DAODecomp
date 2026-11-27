#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU {
const char *fstring(float, int);
class SchemaBlock {
public:
  char pad0[0x28];
  int unk28;
  void add(int, const char *, ...);
  void store(const NxMat34 &value, const char *name, bool attribute);
};
} // namespace NXU
// FUNCTION: 0x008BA970
void NXU::SchemaBlock::store(const NxMat34 &value, const char *name,
                             bool attribute) {
  const float *v = (const float *)&value;
  float m[9];
  for (int j = 0; j < 9; ++j)
    m[j] = v[j];
  int count = unk28 + 1;
  for (int n = 0; n < count; ++n)
    add(0, "  ");
  add(0, "<%s>%s %s %s  %s %s %s  %s %s %s  %s %s %s</%s>\r\n", name,
      fstring(m[0], 0), fstring(m[1], 0), fstring(m[2], 0), fstring(m[3], 0),
      fstring(m[4], 0), fstring(m[5], 0), fstring(m[6], 0), fstring(m[7], 0),
      fstring(m[8], 0), fstring(v[9], 0), fstring(v[10], 0), fstring(v[11], 0),
      name);
}
