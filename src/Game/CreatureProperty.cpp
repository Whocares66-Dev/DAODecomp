#include "CreatureProperty.h"
#include "DerivedFunctionality.h"

#include "CreaturePropertySimple.h"
#include "CreaturePropertyAttribute.h"
#include "CreaturePropertyDepletable.h"
#include "CreaturePropertyDerived.h"
#include "ECBase/ECString.h"
#include <stddef.h>

extern "C" wchar_t *__cdecl wcsncpy(wchar_t *, const wchar_t *, size_t);

__forceinline void PushProperty(std::vector<CreatureProperty *> *list, CreatureProperty *obj, std::wstring *a2)
{
    wcsncpy(obj->name, a2->c_str(), 20);
    list->push_back(obj);
}

// The literals convert at the call (ECString(const char*) 0x004C4140): a temporary bound to
// const ECString& is no /GS buffer, so it sits below the shadow copy of the list parameter.
__forceinline bool NotEqualType(ECBase::ECString &upper, const ECBase::ECString &type)
{
    return upper.operator!=(const_cast<ECBase::ECString *>(&type));
}

class RowTable
{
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

namespace
{
typedef CreatureProperty StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x4 ? 1 : -1];
typedef char StdOffset0_minimum[offsetof(StdLayoutClass0, minimum) == 0x2C ? 1 : -1];
typedef char StdOffset0_minimumAsCleared[offsetof(StdLayoutClass0, minimumAsCleared) == 0x30 ? 1 : -1];
typedef char StdOffset0_maximum[offsetof(StdLayoutClass0, maximum) == 0x34 ? 1 : -1];
typedef char StdOffset0_maximumAsCleared[offsetof(StdLayoutClass0, maximumAsCleared) == 0x38 ? 1 : -1];
} // namespace

// From src/Game/0x00795930_CreatureProperty_CreatureProperty.cpp
// FUNCTION: 0x00795930 CreatureProperty::~CreatureProperty

// From src/Game/0x00795940_CreatureProperty_GetCurrent.cpp
// FUNCTION: 0x00795940
float CreatureProperty::GetCurrent()
{
    return (-1.0f);
}

// From src/Game/0x00796230_CreatureProperty_Create.cpp
// FUNCTION: 0x00796230
CreatureProperty *CreatureProperty::Create(ECBase::ECString *a1, std::wstring *a2, std::vector<CreatureProperty *> *a3,
                                           void *container, int engineLink)
{
    CreatureProperty *obj;
    ECBase::ECString upper = a1->ToUpperAscii();
    if (upper == "ATTRIBUTE")
    {
        obj = new CreaturePropertyAttribute(container, engineLink);
    }
    else if (upper == "SIMPLE")
    {
        obj = new CreaturePropertySimple(container, engineLink);
    }
    else if (upper == "DEPLETABLE")
    {
        obj = new CreaturePropertyDepletable(container, engineLink);
    }
    else if (upper == "DERIVED")
    {
        obj = new CreaturePropertyDerived(container, engineLink);
    }
    else
    {
        NotEqualType(upper, "INVALID");
        obj = new CreaturePropertySimple(container, engineLink);
    }
    PushProperty(a3, obj, a2);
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
void CreatureProperty::DefineSaveStruct(Gff4::Template *templ)
{
    templ->AddField(0x3fe1, Gff4::FieldType(2));
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int CreaturePropertySimple::vf00()
{
    return 2;
}

float CreatureProperty::GetBase()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CreatureProperty::SetRegenerationParameter(int, int)
{
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float CreatureProperty::GetModifier()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::AddCurrent(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::AddModifier(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::Regenerate(int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetCurrent(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetMinimumCurrent(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CreatureProperty::SetModifier(float)
{
}
