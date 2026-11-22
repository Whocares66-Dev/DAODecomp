#include <string.h>
#include <stddef.h>
extern "C" wchar_t* __cdecl wcsncpy(wchar_t*, const wchar_t*, size_t);
namespace std {
class wstring {
public:
 int allocator; wchar_t buf[8]; unsigned len, capacity;
 wstring(const char*); ~wstring();
};
template<class T> class vector { public: void push_back(void*); };
}
namespace ECBase { class ECString { public: int pad[7]; ECString(const char* s) { ((std::wstring*)this)->std::wstring::wstring(s); } ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); } bool operator==(const ECString&); bool operator!=(ECString*); }; }
class String { public: std::wstring ToUpperAscii(); };
class CreatureProperty {
public:
 virtual void vf00() = 0; virtual ~CreatureProperty(); virtual void* Clone(void*) = 0; virtual float GetTotal() = 0;
 virtual void SetBase(float); virtual float GetBase(); virtual float GetModifier(); virtual void AddModifier(float); virtual void SetModifier(float); virtual float GetCurrent(); virtual void AddCurrent(float); virtual void SetCurrent(float); virtual void SetMinimumCurrent(float); virtual void Regenerate(int); virtual void SetRegenerationParameter(int,int); virtual int GetSaveStructType() = 0; virtual bool IsModified(); virtual void WriteToSave(void*); virtual void ReadFromSave(void*); virtual void ClearModified();
 wchar_t name[20]; float minimum, minimumAsCleared, maximum, maximumAsCleared;
 static CreatureProperty* Create(String*, std::wstring*, std::vector<CreatureProperty*>*, void*, int);
};
class DerivedFunctionality { public: virtual ~DerivedFunctionality(); int engineLink; void* owner; bool evaluating; };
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

