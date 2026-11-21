#include <string.h>
namespace std { template<class T> struct vector { int pad[4]; vector(unsigned int n); void _Tidy() throw(); ~vector() { _Tidy(); } }; }
namespace Gff4 {
struct FieldType { unsigned int v; FieldType(unsigned int x) : v(x) {} FieldType(const FieldType& o) : v(o.v) {} };
struct Hdr { unsigned int id; int a,b,c; Hdr() { memset(this,0,16); } };
class Template { public: Hdr h; std::vector<void*> fields; Template(unsigned int i) : fields(0) { h.id=i; } void AddField(unsigned int id, FieldType typeWord); void AddField(unsigned int id, unsigned int tw) { AddField(id, FieldType(tw)); } };
class RootedFile { public: int AddTemplate(void* t); };
}
class PlotManager { public: static unsigned int __cdecl BuildSaveTemplate(void* registry); };
// FUNCTION: 0x0075D7F0
unsigned int __cdecl PlotManager::BuildSaveTemplate(void* registry) {
 Gff4::Template t2(0x524d4c50);
 Gff4::Template t1(0x4e454c50);
 t1.AddField(0x4012, 0xe);
 t1.AddField(0x4013, 4);
 t1.AddField(0x4014, 4);
 t1.AddField(0x4015, 4);
 t1.AddField(0x4016, 4);
 t2.AddField(0x4011, ((Gff4::RootedFile*)registry)->AddTemplate(&t1) | 0xc0000000);
 t2.AddField(0x4089, 0x8000000e);
 return ((Gff4::RootedFile*)registry)->AddTemplate(&t2);
}
