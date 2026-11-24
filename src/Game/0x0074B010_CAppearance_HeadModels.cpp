#include "ECBase/ECString.h"
#include "CRules.h"
namespace std {

template<class T> struct vector { void resize(unsigned); void push_back(const T&); };

}
namespace ECBase {
template<class T> struct ECDynArray { void InsertAt(const T&, unsigned); }; }
class Core { public: template<class T> T* VectorAtOrEmpty(unsigned); };
extern CRules* g_rules;
class CAppearance {
public:
 char pad0[0x50]; unsigned char gender; char pad51[7]; unsigned short appearanceType; char pad5a[4]; bool helmetFullFace;
 char pad5f[0x12a-0x5f]; unsigned short slotBaseItem[7];
 __declspec(noinline) unsigned short GetSlotBaseItem(unsigned char); unsigned char GetSlotVariation(unsigned char);
 wchar_t GenderLetter(unsigned char);
 __forceinline unsigned char getGender() { return gender; }
 ECBase::ECString PartModelName(unsigned char, bool, bool);
 __forceinline unsigned short getAppearanceType() { return appearanceType; }
 bool HeadModels(std::vector<ECBase::ECString>*, bool, bool);
};
unsigned short CAppearance::GetSlotBaseItem(unsigned char slot) { if (slot < 7) return slotBaseItem[slot]; return 0xffff; }
// FUNCTION: 0x0074B010
bool CAppearance::HeadModels(std::vector<ECBase::ECString>* names, bool flag, bool fixed)
{
 if (fixed) names->resize(6);
 ECBase::ECString model;
 bool helmet = false;
 unsigned short item = GetSlotBaseItem(5);
 unsigned char variation = GetSlotVariation(5);
 ECBase::ECString suffix;
 g_rules->GetString(2, getAppearanceType(), 0xdc9c928d, &suffix);
 if (suffix.size() > 0) {
  ECBase::ECString race, prefix, sex;
  g_rules->GetString(2, getAppearanceType(), 0x364f5082, &race);
  if (g_rules->GetString(2, getAppearanceType(), 0x7b02eb1a, &sex) == true && sex.size())
   ECBase::ECString::Format(&prefix, L"%hc%hc_", *race.c_str(), *sex.c_str());
  else
   ECBase::ECString::Format(&prefix, L"%hc%hc_", *race.c_str(), GenderLetter(getGender()));
  ECBase::ECString::Format(&model, L"%s%s", prefix.c_str(), suffix.c_str());
  if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(4) = model; else names->push_back(model);
 }
 ECBase::ECString type;
 g_rules->GetString(2, getAppearanceType(), 0x5d092182, &type);
 if (variation != 0xff && item != 0xffff && ((ECBase::ECString*)&type)->ToLowerAscii()[0] == L'p') {
  helmet = true;
  model = PartModelName(5, false, true);
  if (model.size()) names->push_back(model);
  int table;
  if (g_rules->GetInt(6, item, 0x43b54707, &table) == true) {
   int full = 0;
   g_rules->GetInt(table, variation, 0xea1105a5, &full);
   helmetFullFace = full != 0;
  }
 } else helmetFullFace = false;
 if (helmetFullFace == true) {
  model = PartModelName(1, true, flag);
  model = ((ECBase::ECString*)&model)->Left(model.size() - 1) + "2" + ((ECBase::ECString*)&model)->Right(1);
  if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(1) = model; else names->push_back(model); }
 } else {
  model = PartModelName(1, true, flag);
  if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(1) = model; else names->push_back(model); }
  model = PartModelName(0, true, flag);
  if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(0) = model; else ((ECBase::ECDynArray<ECBase::ECString>*)names)->InsertAt(model, 0); }
  model = PartModelName(3, true, flag);
  if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(3) = model; else names->push_back(model); }
  if (!helmet) {
   model = PartModelName(2, true, flag);
   if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(2) = model; else names->push_back(model); }
  }
  model = PartModelName(5, true, flag);
  if (model.size()) { if (fixed) *((Core*)names)->VectorAtOrEmpty<ECBase::ECString>(5) = model; else names->push_back(model); }
 }
 return true;
}



