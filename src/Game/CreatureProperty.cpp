#include "../../include/CreatureProperty.h"
#include "../../include/DerivedFunctionality.h"

// This file's own view of the template: the real Gff4/Template.h cannot be included here, because the header's
// std::wstring / std::vector layout views (the matched Create) clash with the real <string>/<vector>.
namespace Gff4 {
class FieldType { public: unsigned int value; FieldType(unsigned int v) : value(v) {} FieldType(const FieldType& o) : value(o.value) {} };
class Template { public: void AddField(unsigned int, FieldType); };
}

extern float DAT_00ae2e00;

extern "C" wchar_t* __cdecl wcsncpy(wchar_t*, const wchar_t*, size_t);

namespace ECBase {
class ECString { public: int pad[7]; ECString(const char* s) { ((std::wstring*)this)->std::wstring::wstring(s); } ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); } bool operator==(const ECString&); bool operator!=(ECString*); };
}

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
 CreaturePropertySimple(void*,int); virtual void vf00(); virtual ~CreaturePropertySimple(); virtual void* Clone(void*); virtual float GetTotal(); virtual void SetBase(float); virtual float GetBase(); virtual int GetSaveStructType(); virtual bool IsModified(); virtual void WriteToSave(void*); virtual void ReadFromSave(void*); virtual void ClearModified();
 float base, baseAsCleared;
};

class CreaturePropertyAttribute : public CreaturePropertySimple {
public:
 CreaturePropertyAttribute(void* stats,int link):CreaturePropertySimple(stats,link) { modifier = 0.0; modifierAsCleared = 0.0; }
 virtual ~CreaturePropertyAttribute(); virtual void* Clone(void*); virtual float GetTotal(); virtual float GetModifier(); virtual void AddModifier(float); virtual void SetModifier(float); virtual int GetSaveStructType(); virtual bool IsModified(); virtual void WriteToSave(void*); virtual void ReadFromSave(void*); virtual void ClearModified();
 float modifier, modifierAsCleared;
};

class CreaturePropertyDepletable : public CreaturePropertySimple { public: CreaturePropertyDepletable(void*,int); char pad[0x28]; };

class CreaturePropertyDerived : public CreatureProperty, public DerivedFunctionality { public: CreaturePropertyDerived(void*,int); virtual void vf00(); virtual ~CreaturePropertyDerived(); virtual void* Clone(void*); virtual float GetTotal(); virtual int GetSaveStructType(); };

__forceinline void PushProperty(std::vector<CreatureProperty*>* list, CreatureProperty* obj, std::wstring* a2) {
 const wchar_t* src;
 if (*(unsigned*)((char*)a2+0x18) >= 8) src = *(wchar_t**)((char*)a2+4);
 else src = (wchar_t*)((char*)a2+4);
 wcsncpy(obj->name, src, 20);
 list->push_back(&obj);
}

__forceinline bool EqualType(ECBase::ECString& upper, const char* type) { return upper == ECBase::ECString(type); }

extern "C" wchar_t * __cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);

class RowTable {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void GetRowValue(unsigned int row, unsigned int key, float *out);
};

#include <stddef.h>
namespace {
typedef CreatureProperty StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];
typedef char StdOffset0_minimum[offsetof(StdLayoutClass0, minimum) == 0x2C ? 1 : -1];
typedef char StdOffset0_minimumAsCleared[offsetof(StdLayoutClass0, minimumAsCleared) == 0x30 ? 1 : -1];
typedef char StdOffset0_maximum[offsetof(StdLayoutClass0, maximum) == 0x34 ? 1 : -1];
typedef char StdOffset0_maximumAsCleared[offsetof(StdLayoutClass0, maximumAsCleared) == 0x38 ? 1 : -1];
}

// From src/Game/0x00795930_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x00795930
CreatureProperty::~CreatureProperty() {}

// From src/Game/0x00795940_CreatureProperty_GetCurrent.cpp
// FUNCTION: 0x00795940
float CreatureProperty::GetCurrent()
{
    return DAT_00ae2e00;
}

// From src/Game/0x00796230_CreatureProperty_Create.cpp
// FUNCTION: 0x00796230
CreatureProperty* CreatureProperty::Create(String* a1, std::wstring* a2, std::vector<CreatureProperty*>* a3, void* container, int engineLink)
{
 std::vector<CreatureProperty*>* list[1] = {a3};
 CreatureProperty* obj;
 std::wstring value = a1->ToUpperAscii();
 ECBase::ECString& upper = *(ECBase::ECString*)&value;
 if (EqualType(upper, "ATTRIBUTE")) {
  obj = new CreaturePropertyAttribute(container, engineLink);
 } else if (EqualType(upper, "SIMPLE")) {
  obj = new CreaturePropertySimple(container, engineLink);
 } else if (EqualType(upper, "DEPLETABLE")) {
  obj = new CreaturePropertyDepletable(container, engineLink);
 } else if (EqualType(upper, "DERIVED")) {
  obj = new CreaturePropertyDerived(container, engineLink);
 } else {
  { ECBase::ECString temp("INVALID");
  upper.operator!=(&temp); }
  obj = new CreaturePropertySimple(container, engineLink);
 }
 PushProperty(list[0], obj, a2);
 return obj;
}

// From src/Game/0x0079C330_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x0079C330
CreatureProperty::CreatureProperty(void *source)
{
    char *src = (char *)source;
    minimum = *(float *)(src + 0x2c);
    minimumAsCleared = *(float *)(src + 0x30);
    maximum = *(float *)(src + 0x34);
    maximumAsCleared = *(float *)(src + 0x38);
    wcsncpy(name, (wchar_t *)(src + 4), 0x14);
}

// From src/Game/0x0079C370_CreatureProperty_SetLimits.cpp
// FUNCTION: 0x0079C370
void CreatureProperty::SetLimits(float maximum, float minimum)
{
    this->maximum = maximum;
    this->minimum = minimum;
}

// From src/Game/0x0079C390_CreatureProperty_SetLimitsFromRow.cpp
// FUNCTION: 0x0079C390
void CreatureProperty::SetLimitsFromRow(void *table, unsigned int row)
{
    RowTable *t = (RowTable *)table;
    float maximum;
    float minimum;
    t->GetRowValue(row, 0x61d4debf, &maximum);
    t->GetRowValue(row, 0xb8f84387, &minimum);
    SetLimits(maximum, minimum);
}

// From src/Game/0x0079C3F0_CreatureProperty_IsModified.cpp
// FUNCTION: 0x0079C3F0
bool CreatureProperty::IsModified()
{
    if (minimum == minimumAsCleared && maximum == maximumAsCleared)
        return false;
    return true;
}

// From src/Game/0x0079C420_CreatureProperty_ClearModified.cpp
// FUNCTION: 0x0079C420
void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

// From src/Game/0x0079D280_CreatureProperty_DefineSaveStruct.cpp
// FUNCTION: 0x0079D280
void CreatureProperty::DefineSaveStruct(Gff4::Template* templ)
{
    templ->AddField(0x3fe1, Gff4::FieldType(2));
}
