#include <string.h>
namespace std { template<class T> class vector { public: vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); } void* first; void* last; void* end; void* extra; }; }
namespace Gff4 {
struct FieldType { unsigned int value; FieldType(unsigned int v): value(v) {} FieldType(const FieldType& o): value(o.value) {} };
struct Template { unsigned int id; int a,b,c; Template() { memset(this,0,16); } void AddField(unsigned int, FieldType); };
class RootedFile { public: int AddTemplate(void*); };
}
struct SaveTemplate : Gff4::Template { std::vector<void*> items; SaveTemplate(unsigned int tag): items(0) { id=tag; } };
class CreaturePropertySimple { public: static void DefineSaveStruct(void*,void*); static int s_saveTemplate; };
class CreaturePropertyAttribute { public: static void DefineSaveStruct(Gff4::Template*,void*); static int s_saveTemplate; };
class CreaturePropertyDepletable { public: static void DefineSaveStruct(void*,void*); static int s_saveTemplate; };
__forceinline void AddSaveField(Gff4::Template* t, unsigned int id) { t->AddField(id, Gff4::FieldType(0xa000ffff)); }
class CreatureProperties { public: static void RegisterSaveStructs(Gff4::Template*, Gff4::RootedFile*); };
// FUNCTION: 0x00796B50
void CreatureProperties::RegisterSaveStructs(Gff4::Template* templ, Gff4::RootedFile* registry) {
 SaveTemplate simple(0x4c504d53);
 CreaturePropertySimple::DefineSaveStruct(&simple,registry);
 CreaturePropertySimple::s_saveTemplate=registry->AddTemplate(&simple);
 SaveTemplate attr(0x52545441);
 CreaturePropertyAttribute::DefineSaveStruct(&attr,registry);
 CreaturePropertyAttribute::s_saveTemplate=registry->AddTemplate(&attr);
 SaveTemplate depl(0x544c5044);
 CreaturePropertyDepletable::DefineSaveStruct(&depl,registry);
 CreaturePropertyDepletable::s_saveTemplate=registry->AddTemplate(&depl);
 AddSaveField(templ,0x3fde);
 AddSaveField(templ,0x3fdf);
 AddSaveField(templ,0x3fe0);
}




