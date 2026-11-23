namespace NXU {
struct Item { unsigned a,b,c,d; };
struct Array { Item* first; Item* last; };
class SchemaBlock {
public:
 char pad0[0x28]; int unk28;
 void add(int, const char*, ...);
 void store(const Array& values, const char* name, bool attribute);
};
}
// FUNCTION: 0x008BB0E0
void NXU::SchemaBlock::store(const Array& values, const char* name, bool attribute) {
 int count = unk28 + 1;
 for (int i=0; i<count; ++i) add(0, "  ");
 add(0, "<%s>", name);
 unsigned lines = 0;
 bool newline = false;
 for (unsigned i=0; i < (unsigned)(values.last-values.first); ++i) {
  const Item& v = values.first[i];
  add(0, "%u %u %u %u  ", v.a,v.b,v.c,v.d);
  if (((i+1)&3)==0) {
   add(0, "\r\n");
   int n = unk28+2;
   for (int j=0;j<n;++j) add(0,"  ");
   ++lines; newline=true;
  } else newline=false;
 }
 if (!newline && lines) {
  add(0,"\r\n");
  int n=unk28+1;
  for (int j=0;j<n;++j) add(0,"  ");
 }
 add(0,"</%s>\r\n",name);
}

