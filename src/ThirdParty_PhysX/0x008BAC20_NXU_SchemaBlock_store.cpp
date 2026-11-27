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
  void store(const NxBounds3 &value, const char *name, bool attribute);
};
} // namespace NXU
// FUNCTION: 0x008BAC20
void NXU::SchemaBlock::store(const NxBounds3 &value, const char *name,
                             bool attribute) {
  int count = unk28 + 1;
  for (int i = 0; i < count; ++i)
    add(0, "  ");
  add(0, "<%s>%s %s %s  %s %s %s</%s>\r\n", name, fstring(value.min.x, 0),
      fstring(value.min.y, 0), fstring(value.min.z, 0), fstring(value.max.x, 0),
      fstring(value.max.y, 0), fstring(value.max.z, 0), name);
}
