namespace NXU {
struct Array { unsigned char* first; unsigned char* last; };
class SchemaBlock {
public:
 char pad0[0x28]; int unk28;
 void add(int, const char*, ...);
 void store(const Array& values, const char* name, bool attribute);
};
}
// FUNCTION: 0x008BA640
void NXU::SchemaBlock::store(const Array& values, const char* name, bool attribute)
{
 int count = unk28 + 1;
 for (int i=0; i<count; ++i) add(0, "  ");
 add(0, "<%s>", name);
 unsigned int lines = 0;
 bool newline = false;
 for (unsigned int i=0; i<(unsigned int)(values.last-values.first); ++i) {
  add(0, "%02X", values.first[i]);
  if (((i+1)&63)==0) {
   add(0, "\r\n");
   int n = unk28 + 2;
   for (int j=0; j<n; ++j) add(0, "  ");
   ++lines;
   newline = true;
  } else newline = false;
 }
 if (!newline && lines) {
  add(0, "\r\n");
  int n = unk28 + 1;
  for (int j=0; j<n; ++j) add(0, "  ");
 }
 add(0, "</%s>\r\n", name);
}
