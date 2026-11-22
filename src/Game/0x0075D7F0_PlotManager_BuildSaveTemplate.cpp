#include <string.h>
// Keep the two verified vector layouts distinct in this translation unit.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector
#include "Gff4/Template.h"
namespace std { template<> void vector<unsigned int>::_Tidy() throw(); }
struct VectorCleanup : std::vector<unsigned int> {
 using std::vector<unsigned int>::_Tidy;
};

inline Gff4::Template::Template(unsigned int id) : unkC((memset(this, 0, 16), unkC)), fields(0) {
 templateId = id;
}
struct FieldWord : Gff4::FieldType {
 FieldWord(unsigned int x) { value = x; }
 FieldWord(const FieldWord& o) { value = o.value; }
};
static __forceinline void AddSaveField(Gff4::Template& t, unsigned int id, unsigned int word) {
 typedef void (Gff4::Template::*RealMethod)(unsigned int, Gff4::FieldType);
 typedef void (Gff4::Template::*WordMethod)(unsigned int, FieldWord);
 (t.*reinterpret_cast<WordMethod>(static_cast<RealMethod>(&Gff4::Template::AddField)))(id, FieldWord(word));
}
struct SaveTemplate : Gff4::Template {
 SaveTemplate(unsigned int id) : Gff4::Template(id) {}
 ~SaveTemplate() { reinterpret_cast<VectorCleanup*>(&fields)->_Tidy(); }
};
class PlotManager { public: static unsigned int __cdecl BuildSaveTemplate(void* registry); };
// FUNCTION: 0x0075D7F0
unsigned int __cdecl PlotManager::BuildSaveTemplate(void* registry) {
 SaveTemplate t2(0x524d4c50);
 SaveTemplate t1(0x4e454c50);
 AddSaveField(t1, 0x4012, 0xe);
 AddSaveField(t1, 0x4013, 4);
 AddSaveField(t1, 0x4014, 4);
 AddSaveField(t1, 0x4015, 4);
 AddSaveField(t1, 0x4016, 4);
 AddSaveField(t2, 0x4011, ((Gff4::RootedFile*)registry)->AddTemplate(&t1) | 0xc0000000);
 AddSaveField(t2, 0x4089, 0x8000000e);
 return ((Gff4::RootedFile*)registry)->AddTemplate(&t2);
}
