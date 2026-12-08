#pragma once

#include <string.h>
#include <stddef.h>
namespace Gff4
{
class Template;
}

#include "VC8StringOperations.h"
#include <vector>
namespace Gff4 { class RootedFile; }
namespace Gff4 { class BlockRef; }
class CreaturePropertySimple;
class CreatureProperties;
class C2DASource;

namespace ECBase
{
class ECString;
}

class CreatureProperty
{
  public:
    virtual int vf00() = 0;
    virtual ~CreatureProperty()
    {
    }
    virtual CreatureProperty *Clone(CreatureProperties *) = 0;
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
    virtual void WriteToSave(Gff4::BlockRef *);
    virtual void ReadFromSave(Gff4::BlockRef *);
    virtual void ClearModified();
    static CreatureProperty *Create(ECBase::ECString *, ECBase::ECString *, std::vector<CreatureProperty *> *, CreatureProperties *,
                                    int);
    CreatureProperty(CreatureProperty *source);
    // inline in the constructors of the subclasses (CreaturePropertySimple
    // 0x0079C660): the limits and the name zeroed
    __forceinline CreatureProperty()
    {
        minimum = 0.0f;
        minimumAsCleared = 0.0f;
        maximum = 0.0f;
        maximumAsCleared = 0.0f;
        memset(name, 0, 20);
    }
    void SetLimits(float maximum, float minimum);
    void SetLimitsFromRow(C2DASource *table, unsigned int row);
    static void DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry);
    wchar_t name[20];       // +0x4
    float minimum;          // +0x2C
    float minimumAsCleared; // +0x30
    float maximum;          // +0x34
    float maximumAsCleared; // +0x38
};

typedef char CreatureProperty_name_at_0x4[offsetof(CreatureProperty, name) == 0x4 ? 1 : -1];
typedef char CreatureProperty_minimum_at_0x2C[offsetof(CreatureProperty, minimum) == 0x2C ? 1 : -1];
typedef char CreatureProperty_maximumAsCleared_at_0x38[offsetof(CreatureProperty, maximumAsCleared) == 0x38 ? 1 : -1];
typedef char CreatureProperty_size_is_0x3C[sizeof(CreatureProperty) == 0x3C ? 1 : -1];
