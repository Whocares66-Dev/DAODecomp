#pragma once

#include <string.h>
#include <stddef.h>
namespace Gff4 { class Template; }

// Use the SDK types when another canonical header has already included them.
#if !defined(_XSTRING_) || defined(wstring)
namespace std {
// VC8 <string>: error C2976: 'std::vector' : too few template arguments. Keep the matched layout.
class wstring {
public:
 int allocator; wchar_t buf[8]; unsigned len, capacity;
 wstring(const char*); ~wstring();
};
}
#endif

#if !defined(_VECTOR_) || defined(vector)
namespace std {
// VC8 <vector>: error C2371: 'std::wstring' : redefinition; different basic types. Keep the matched layout.
template<class T> class vector { public: void push_back(void*); };
}
#endif

class String { public: std::wstring ToUpperAscii(); };

class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void* Clone(void*) = 0;
    virtual float GetTotal() = 0;
    virtual void SetBase(float);
    virtual float GetBase();
    virtual float GetModifier();
    virtual void AddModifier(float);
    virtual void SetModifier(float);
    virtual float GetCurrent();
    virtual void AddCurrent(float);
    virtual void SetCurrent(float);
    virtual void SetMinimumCurrent(float);
    virtual void Regenerate(int);
    virtual void SetRegenerationParameter(int, int);
    virtual int GetSaveStructType() = 0;
    virtual bool IsModified();
    virtual void WriteToSave(void*);
    virtual void ReadFromSave(void*);
    virtual void ClearModified();
    static CreatureProperty* Create(String*, std::wstring*, std::vector<CreatureProperty*>*, void*, int);
    CreatureProperty(void *source);
    // inline in the constructors of the subclasses (CreaturePropertySimple 0x0079C660): the limits and the name zeroed
    __forceinline CreatureProperty() {
        minimum = 0.0f;
        minimumAsCleared = 0.0f;
        maximum = 0.0f;
        maximumAsCleared = 0.0f;
        memset(name, 0, 20);
    }
    void SetLimits(float maximum, float minimum);
    void SetLimitsFromRow(void *table, unsigned int row);
    static void DefineSaveStruct(Gff4::Template* templ);
    wchar_t name[20];  // +0x4 own, 6 files; also: Name name (base-of-matched, 1 files)
    float minimum;  // +0x2C own, 13 files; also: ? minimum (base-of-matched, 4 files)
    float minimumAsCleared;  // +0x30 own, 11 files; also: int unk30 (own, 2 files), ? minimumAsCleared (base-of-matched, 4 files)
    float maximum;  // +0x34 own, 13 files; also: ? maximum (base-of-matched, 4 files)
    float maximumAsCleared;  // +0x38 own, 11 files; also: float minimum, minimumAsCleared, maximum, maximumAsCleared (base-of-matched, 4 files)
};
