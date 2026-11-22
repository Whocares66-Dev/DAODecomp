class C2DASource {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
 virtual void GetFloatByRowId(unsigned int rowId, unsigned int columnHash, float* out);
 virtual void GetIntByRowId(unsigned int rowId, unsigned int columnHash, int* out);
};
class GdaStore { public: C2DASource* FindTable(unsigned int tableId); };
struct CRules { int unk0; GdaStore* gdaStore; };
extern CRules* g_rules;
class PropertyValue { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual float GetValue(); };
extern "C" void __cdecl _invalid_parameter_noinfo();
class CreatureProperties {
public:
 typedef PropertyValue* T;
 int unk0; T* begin; T* end;
 void* GetProperty(unsigned int index);
 __forceinline unsigned size() const { return begin == 0 ? 0 : end - begin; }
 __forceinline T& operator[](unsigned index) { if (!(index < size())) _invalid_parameter_noinfo(); return begin[index]; }
 static T s_default;
 __forceinline T* Find(unsigned index) { if (index < size()) return &(*this)[index]; return &s_default; }
 __forceinline float GetValue(unsigned int index) {
  if (index < size() && *Find(index) != 0) return (*(T*)GetProperty(index))->GetValue();
  return 0.0f;
 }
};
class CCCreatureStats { public:
 int pad0[0x190/4]; CreatureProperties props;
 bool HasAbility(unsigned int ability, int abilityType);
 __forceinline float GetPropertyFloat(unsigned int index) { return props.GetValue(index); }
};
namespace SmartData { class Attribute { public: CCCreatureStats* Get(); }; }
class CCCreature { public: int pad0[0x7c4/4]; SmartData::Attribute stats; };
class CCItem { public:
 int pad0[0x464/4]; unsigned short baseItem;
 int GetMaterialTypeMaterial();
 void GetRequirement(int index, int* property, float* value, CCCreature* creature);
};
// FUNCTION: 0x00755270
void CCItem::GetRequirement(int index, int* property, float* value, CCCreature* creature) {
 *property = 0;
 *value = 0.0f;
 C2DASource* table = g_rules->gdaStore->FindTable(6);
 if (table != 0) {
  unsigned h1, h2;
  switch(index) {
  case 0: h1=0x4f10f824; h2=0xe9cd3a6c; break;
  case 1: h1=0x643dabe7; h2=0x67423d8f; break;
  default: return;
  }
  table->GetIntByRowId(baseItem,h1,property);
  table->GetFloatByRowId(baseItem,h2,value);
  int material = GetMaterialTypeMaterial();
  if (material != 0) {
   C2DASource* t2 = g_rules->gdaStore->FindTable(0x9f);
   if (t2 != 0) {
    float tmp = 0.0f;
    t2->GetFloatByRowId(material,0xa8da350f,&tmp);
    *value = *value + tmp;
   }
  }
  if (creature != 0 && *property == 1) {
   SmartData::Attribute* attr = &creature->stats;
   CCCreatureStats* stats = attr->Get();
   if (stats->HasAbility(0x427f,2)) {
    float b;
    float a = attr->Get()->GetPropertyFloat(1);
    b = attr->Get()->GetPropertyFloat(4);
    if (b > a) *property = 4;
   }
  }
 }
}
