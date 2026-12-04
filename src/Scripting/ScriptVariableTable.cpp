// The original translation unit of the object 0x00702490..0x00706270 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ScriptVariableTable.h"
#include "Command.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Gff4/BlockRef.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListReader.h"
#include "Gff4/RootedFile.h"
#include "Gff4/StructReader.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ValueRef.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
#include <utility>
#include <vector>
#include "Gff4/FieldIds.h"

unsigned int g_scriptVarTemplateSVI1;

unsigned int g_scriptVarTemplateSVF1;

unsigned int g_scriptVarTemplateSVS1;

unsigned int g_scriptVarTemplateSVO1;

unsigned int g_scriptVarTemplateSVR1;

__forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

struct RawScriptVariableKey
{
    unsigned int storage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
    __forceinline ScriptVariableKey &ref()
    {
        return *reinterpret_cast<ScriptVariableKey *>(storage);
    }
};

__forceinline const ECBase::ECString &AsRef(const ECBase::ECString &s)
{
    return s;
}

__forceinline const ECBase::ECString &AsString(const wchar_t *const &pointer)
{
    return *reinterpret_cast<const ECBase::ECString *>(&pointer);
}

namespace
{
struct ScopedCommand
{
    Command command;
    ~ScopedCommand()
    {
        command.FreeData();
    }
};

} // namespace

#pragma intrinsic(_ReadBarrier, _ReadWriteBarrier)
#include "Gff4/File.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"
#include "Map.h"
#include "CLCDBase.h"
#include <algorithm>
#include "Gff4/ImageView.h"

namespace Gff4
{
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);

unsigned int __cdecl GetPrimitiveSize(unsigned int type);

} // namespace Gff4

extern const unsigned int DAT_00AF0F9C;

namespace
{
typedef Map<unsigned int, Gff4::Block *> BlockMap;

}

static __forceinline unsigned int ReadOffsetAt(Gff4::Block *block, unsigned int key)
{
    return block->ReadUint32Checked(key, Gff4::TypeWord(4));
}

// the template's index, appended when no equal one is there
static __forceinline unsigned int FindOrAppendTemplate(ECBase::ECDynArray<Gff4::Template> &templates,
                                                       const Gff4::Template *built)
{
    unsigned int found = templates.IndexOf(*built);
    if (found == 0xffffffff)
    {
        found = templates.size();
        templates.push_back(*built);
    }
    return found;
}

static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

// From src/Scripting/ScriptVariableTable.cpp
// FUNCTION: 0x00702490
bool ScriptVariableTable::SaveStructHasList(void *saveStruct)
{
    return static_cast<Gff4::BlockRef *>(saveStruct)->HasField(Gff4::FieldId::ScriptVarTable);
}

// From src/Scripting/0x007024A0_ScriptVariableTable_GetSaveLabelForType.cpp
// FUNCTION: 0x007024A0
unsigned int ScriptVariableTable::GetSaveLabelForType(unsigned char variableType)
{
    switch (variableType)
    {
    case 1:
        return g_scriptVarTemplateSVI1;
    case 2:
        return g_scriptVarTemplateSVF1;
    case 3:
        return g_scriptVarTemplateSVS1;
    case 4:
        return g_scriptVarTemplateSVO1;
    case 12:
        return g_scriptVarTemplateSVR1;
    default:
        return 0;
    }
}

// From src/Scripting/0x00702510_ScriptVariableTable_GetTypeForSaveLabel.cpp
// FUNCTION: 0x00702510
unsigned char ScriptVariableTable::GetTypeForSaveLabel(unsigned int label)
{
    if (label == 0x31495653)
    {
        return 1;
    }
    if (label == 0x31465653)
    {
        return 2;
    }
    if (label == 0x31535653)
    {
        return 3;
    }
    if (label == 0x314f5653)
    {
        return 4;
    }
    char c = (char)(label != 0x31525653);
    c = c - 1;
    return (unsigned char)(c & 0xc);
}

// FUNCTION: 0x007025B0
void *Gff4::File::NewInt32Value(const int *value)
{
    Block *block = NewBlockFwd(TypeWord(5), 0, 0);
    block->WriteUint32(0, (unsigned int *)value);
    return block;
}

// FUNCTION: 0x007025E0
void *Gff4::File::NewFloatValue(const float *value)
{
    Gff4::Field *f = (Gff4::Field *)NewBlockFwd(Gff4::TypeWord(8), 0, 0);
    f->StoreFloat(0, (float *)value);
    return f;
}

// FUNCTION: 0x007028A0
void *Gff4::File::NewUInt32Value(const unsigned int *value)
{
    Block *block = NewBlockFwd(TypeWord(4), 0, 0);
    block->WriteUint32(0, value);
    return block;
}

// From src/Scripting/0x00702BC0_ScriptVariableTable_WriteValueField.cpp
// FUNCTION: 0x00702BC0
void ScriptVariableTable::WriteValueField(ScriptVariable *volatile record, Gff4::BlockRef *saveStruct)
{
    unsigned char *__restrict rec = (unsigned char *)record;
    switch (rec[8])
    {
    case 1: {
        record = *(ScriptVariable **)(rec + 0xc);
        ((Gff4::BlockRef *)saveStruct)->SetInt32(Gff4::FieldId::ScriptVarTableValue, (void *)&record);
        return;
    }
    case 2:
        ((Gff4::BlockRef *)saveStruct)->SetFloat(Gff4::FieldId::ScriptVarTableValue, (float *)(rec + 0xc));
        return;
    case 4: {
        Gff4::BlockRef *save = (Gff4::BlockRef *volatile &)saveStruct;
        record = *(ScriptVariable **)(rec + 0xc);
        save->SetUInt32(Gff4::FieldId::ScriptVarTableValue, (void *)&record);
        return;
    }
    case 3:
    case 12:
        ((Gff4::BlockRef *)saveStruct)->SetStringById(Gff4::FieldId::ScriptVarTableValue, *(void **)(rec + 0xc));
        return;
    }
}

// FUNCTION: 0x00702C70
void ScriptVariableTable::AddValueField(ScriptVariable *record, Gff4::BlockRef *saveStruct)
{
    // The matched copy constructor uses the pool string. The shared GFF header
    // still declares this by-value argument with the legacy std::wstring type.
    typedef void (Gff4::GenericRef::*SetWideString)(ECBase::ECString);
    SetWideString setWideString = reinterpret_cast<SetWideString>(&Gff4::GenericRef::SetWideString);
    Gff4::RefOut field = saveStruct->GetGenericRefField(Gff4::FieldId::ScriptVarTableValue);
    Gff4::GenericRef &ref = *reinterpret_cast<Gff4::GenericRef *>(&field);
    switch (record->type)
    {
    case 1:
        ref.SetInt32(record->intValue);
        return;
    case 2:
        ref.SetFloat(record->floatValue);
        return;
    case 3:
        (ref.*setWideString)(*static_cast<const ECBase::ECString *>(record->value));
        return;
    case 4:
        ref.SetUInt32(record->uintValue);
        return;
    case 12:
        (ref.*setWideString)(*static_cast<const ECBase::ECString *>(record->value));
        return;
    }
}

// From src/Scripting/0x00702D50_ScriptVariableTable_FindVariable.cpp
// FUNCTION: 0x00702D50
ScriptVariable *ScriptVariableTable::FindVariable(ScriptVariableKey *key, unsigned char variableType)
{
    unsigned int typeIndex = variableType;
    for (unsigned int i = 0; i < byType[typeIndex].Count(); ++i)
    {
        if (byType[typeIndex].GetOrDefault(i)->id == key)
        {
            return byType[typeIndex].GetOrDefault(i);
        }
    }
    return 0;
}

bool IsLogSuppressed();

// FUNCTION: 0x00702E90
int ScriptVariableTable::ForScript_GetLocalInt(const ScriptVariableKey *key)
{
    int result = 0;
    ScriptVariable *found = FindVariable(const_cast<ScriptVariableKey *>(key), 1);
    if (found)
    {
        result = found->intValue;
    }
    else
    {
        IsLogSuppressed();
    }
    return result;
}

// FUNCTION: 0x00702FE0
CScriptLocation *ScriptVariableTable::ForScript_GetLocalLocation(const ScriptVariableKey *key)
{
    ScriptVariable *entry = FindVariable(const_cast<ScriptVariableKey *>(key), 5);
    if (entry != 0)
    {
        CScriptLocation *result = static_cast<CScriptLocation *>(::operator new(sizeof(CScriptLocation)));
        if (result != 0)
        {
            const CScriptLocation *source = static_cast<const CScriptLocation *>(entry->value);
            result->position.x = source->position.x;
            result->position.y = source->position.y;
            result->position.z = source->position.z;
            result->orientation.x = source->orientation.x;
            result->orientation.y = source->orientation.y;
            result->orientation.z = source->orientation.z;
            result->area = source->area;
            return result;
        }
        return 0;
    }
    return new CScriptLocation;
}

// From
// src/Scripting/0x00703170_ScriptVariableTable_ForScript_GetLocalCommand.cpp
// FUNCTION: 0x00703170
Command *ScriptVariableTable::ForScript_GetLocalCommand(const ScriptVariableKey *key)
{
    Command *result = 0;
    ScriptVariable *entry = FindVariable(const_cast<ScriptVariableKey *>(key), 9);
    if (entry != 0)
    {
        result = new Command(*static_cast<Command *>(entry->value));
    }
    return result;
}

// From
// src/Scripting/0x00703370_ScriptVariableTable_ForScript_GetLocalResource.cpp
// FUNCTION: 0x00703370
ECBase::ECString ScriptVariableTable::ForScript_GetLocalResource(const ScriptVariableKey *key)
{
    ECBase::ECString result;
    ScriptVariable *v = FindVariable(const_cast<ScriptVariableKey *>(key), 12);
    if (v)
    {
        const ECBase::ECString *src = static_cast<const ECBase::ECString *>(v->value);
        result = *src;
    }
    else
    {
        IsLogSuppressed();
    }
    return result;
}

// From src/Scripting/0x00703480_ScriptVariableTable_ScriptVariableTable.cpp
// FUNCTION: 0x00703480
ScriptVariableTable::~ScriptVariableTable()
{
    for (unsigned int t = 0; t < 13; ++t)
    {
        ECBase::ECDynArray<ScriptVariable> &bucket = byType[t];
        for (unsigned int i = 0; i < bucket.GetSize(); ++i)
            ScriptVariable::FreeValue(&bucket[i]);
    }
}

// From src/Scripting/0x00703BF0_ScriptVariableTable_FindOrCreateVariable.cpp
// FUNCTION: 0x00703BF0
ScriptVariable *ScriptVariableTable::FindOrCreateVariable(void *name, int type, int create)
{
    ScriptVariable *found = FindVariable((ScriptVariableKey *)name, (unsigned char)type);
    if (found == 0 && (char)create != 0)
    {
        return CreateVariable(name, (unsigned char)type);
    }
    return found;
}

// From src/Scripting/0x00703D80_ScriptVariableTable_ScriptVariableTable.cpp
// FUNCTION: 0x00703D80
ScriptVariableTable::ScriptVariableTable()
{
    variableNames = 0;
}

// FUNCTION: 0x00704240
void ScriptVariableTable::ReadFromGff3(CResGFF *gff, unsigned int structRef, int create, bool flag)
{
    struct
    {
        int location, effect, itemProperty, command, event;
    } handles;
    struct
    {
        Gff4::BlockRef itemProperty, effect, command;
    } blocks;
    blocks.command.block = 0;
    blocks.command.blockOffset = 0;
    blocks.command.offset = 0;

    CScriptLocation location;
    CScriptEvent event;
    ScopedCommand savedCommand;
    Command &command = savedCommand.command;
    ECBase::ECString name;
    struct
    {
        char list[20];
        ECBase::ECString value;
    } variables;
    struct
    {
        unsigned element;
        int success;
    } field;

    if (gff->GetList(variables.list, reinterpret_cast<unsigned int *>(structRef), "VarTable"))
    {
        RawScriptVariableKey keyStorage;
        ScriptVariableKey &key = keyStorage.ref();
        for (unsigned index = 0; index < gff->GetListCount(variables.list); ++index)
        {
            gff->GetListElement(&field.element, variables.list, index);
            name = gff->ReadFieldCExoString(&field.element, "Name", &field.success, L"");
            unsigned type = gff->ReadFieldBYTE(&field.element, "Type", &field.success, 0);
            key.ScriptVariableKey_wstring(GetDword_0xD0(), &name, 1);

            switch (type)
            {
            case 1: {
                int value = gff->ReadFieldINT(&field.element, "Value", &field.success, 0);
                ForScript_SetLocalInt(&key, value, create, flag);
                break;
            }
            case 2: {
                float value = gff->ReadFieldFLOAT(&field.element, "Value", &field.success, 0.0f);
                ForScript_SetLocalFloat(&key, value, create, flag);
                break;
            }
            case 3:
                variables.value = gff->ReadFieldCExoString(&field.element, "Value", &field.success, L"");
                ForScript_SetLocalString(&key, &variables.value, create, flag);
                break;
            case 4:
                ForScript_SetLocalObject(&key, -1, create, flag);
                break;
            case 5:
                gff->GetStruct(&handles.location, &field.element, "Value");
                location.ReadFromGff(gff, reinterpret_cast<unsigned>(&handles.location));
                ForScript_SetLocalLocation(&key, &location, create, flag);
                break;
            case 6: {
                unsigned value = gff->ReadFieldDWORD(&field.element, "Value", &field.success, 0);
                ForScript_SetLocalPlayer(&key, value, create, flag);
                break;
            }
            case 8:
                gff->GetStruct(&handles.event, &field.element, "Value");
                event.ReadFromResGFF(gff, reinterpret_cast<unsigned>(&handles.event));
                ForScript_SetLocalEvent(&key, &event, create, flag);
                break;
            case 9:
                gff->GetStruct(&handles.command, &field.element, "Value");
                command.Read(gff, reinterpret_cast<int>(&handles.command), blocks.command);
                ForScript_SetLocalCommand(&key, &command, create, flag);
                break;
            case 10: {
                gff->GetStruct(&handles.effect, &field.element, "Value");
                CGameEffect effect(0);
                blocks.effect.block = 0;
                blocks.effect.blockOffset = 0;
                blocks.effect.offset = 0;
                effect.ReadFromSave(gff, reinterpret_cast<unsigned>(&handles.effect), &blocks.effect);
                ForScript_SetLocalEffect(&key, &effect, create, flag);
                break;
            }
            case 11: {
                gff->GetStruct(&handles.itemProperty, &field.element, "Value");
                CGameEffect itemProperty(0);
                blocks.itemProperty.block = 0;
                blocks.itemProperty.blockOffset = 0;
                blocks.itemProperty.offset = 0;
                itemProperty.ReadFromSave(gff, reinterpret_cast<unsigned>(&handles.itemProperty), &blocks.itemProperty);
                ForScript_SetLocalItemProperty(&key, &itemProperty, create, flag);
                break;
            }
            case 12: {
                ECBase::ECString resource(
                    AsRef(gff->ReadFieldCExoString(&field.element, "Value", &field.success, L"")));
                ForScript_SetLocalResource(&key, &resource, create, flag);
                break;
            }
            }
        }
    }
}

// From src/Scripting/0x007048D0_ScriptVariableTable_DefineSaveStruct.cpp
// FUNCTION: 0x007048D0
void ScriptVariableTable::DefineSaveStruct(void *builder, void *registry)
{
    Gff4::Template svi(0x31495653);
    AddFieldInline(svi, Gff4::FieldId::ScriptVarTableName, 0xe);
    AddFieldInline(svi, Gff4::FieldId::ScriptVarTableValue, 5);
    g_scriptVarTemplateSVI1 = ((Gff4::RootedFile *)registry)->AddTemplate(&svi);

    Gff4::Template svf(0x31465653);
    AddFieldInline(svf, Gff4::FieldId::ScriptVarTableName, 0xe);
    AddFieldInline(svf, Gff4::FieldId::ScriptVarTableValue, 8);
    g_scriptVarTemplateSVF1 = ((Gff4::RootedFile *)registry)->AddTemplate(&svf);

    Gff4::Template svs(0x31535653);
    AddFieldInline(svs, Gff4::FieldId::ScriptVarTableName, 0xe);
    AddFieldInline(svs, Gff4::FieldId::ScriptVarTableValue, 0xe);
    g_scriptVarTemplateSVS1 = ((Gff4::RootedFile *)registry)->AddTemplate(&svs);

    Gff4::Template svo(0x314f5653);
    AddFieldInline(svo, Gff4::FieldId::ScriptVarTableName, 0xe);
    AddFieldInline(svo, Gff4::FieldId::ScriptVarTableValue, 4);
    g_scriptVarTemplateSVO1 = ((Gff4::RootedFile *)registry)->AddTemplate(&svo);

    Gff4::Template svr(0x31525653);
    AddFieldInline(svr, Gff4::FieldId::ScriptVarTableName, 0xe);
    AddFieldInline(svr, Gff4::FieldId::ScriptVarTableValue, 0xe);
    g_scriptVarTemplateSVR1 = ((Gff4::RootedFile *)registry)->AddTemplate(&svr);

    AddFieldInline(*(Gff4::Template *)builder, Gff4::FieldId::ScriptVarTable, 0xa000ffff);
}

template <class T> __forceinline T &DynArrayGet(ECBase::ECDynArray<T> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
    {
        if (sizeof(T) == 20)
            _ReadWriteBarrier();
        return arr.RawFirstRef()[i];
    }
    return ECBase::ECDynArray<T>::s_default;
}

// From src/Scripting/0x00704BA0_ScriptVariableTable_WriteToSaveFixedList.cpp
// FUNCTION: 0x00704BA0
void ScriptVariableTable::WriteToSaveFixedList(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block)
    {
        Gff4::BlockRef list;
        saveStruct->GetStructListField(&list, Gff4::FieldId::ScriptVarTable);
        if (list.block)
        {
            ScriptVariable key;
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            ECBase::ECDynArray<std::pair<unsigned int, unsigned int> > missing(0);
            unsigned int slot = 0;
            ECBase::ECDynArray<ScriptVariable> *cell = byType;
            do
            {
                unsigned int idx = 0;
                unsigned int j = 0;
                if (cell->GetSize() > 0)
                {
                    do
                    {
                        j = 0;
                        key = DynArrayGet(*cell, idx);
                        if ((unsigned char)key.flag)
                        {
                            const unsigned int count = list.GetListCount();
                            if (count)
                            {
                                for (; j < count; ++j)
                                {
                                    Gff4::BlockRef tmp;
                                    elem = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&tmp, j));
                                    unsigned char def8;
                                    const wchar_t *def32;
                                    if (elem.block &&
                                        elem.GetUInt8(Gff4::FieldId::ScriptVarTableType, &(def8 = 0)) == key.type &&
                                        key.id.NameEquals_wstring(&elem.GetStringById(Gff4::FieldId::ScriptVarTableName,
                                                                                      AsString(def32 = 0))))
                                    {
                                        AddValueField(&key, &elem);
                                        goto nextVariable;
                                    }
                                }
                            }
                            {
                                std::pair<unsigned int, unsigned int> p;
                                p.first = slot;
                                p.second = idx;
                                missing.push_back(p);
                            }
                        }
                    nextVariable:
                        ++idx;
                    } while (idx < cell->GetSize());
                }
                ++slot;
                ++cell;
            } while (slot < 13);
            if (!missing.IsEmpty())
            {
                unsigned int base = list.GetListCount();
                unsigned int extra = missing.InlineSize();
                list.ResizeList(base + extra);
                for (unsigned int i = 0; i < extra; ++i)
                {
                    std::pair<unsigned int, unsigned int> p = DynArrayGet(missing, i);
                    key = DynArrayGet(byType[p.first], p.second);
                    Gff4::BlockRef tmp;
                    elem = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&tmp, base + i));
                    elem.SetUInt8(Gff4::FieldId::ScriptVarTableType, &key.type);
                    elem.SetStringById(Gff4::FieldId::ScriptVarTableName, &key.id.GetName());
                    AddValueField(&key, &elem);
                }
            }
        }
    }
}

__declspec(noinline) ScriptVariableNames *ScriptVariableTable::GetDword_0xD0()
{
    return variableNames;
}

// From src/Scripting/0x00704F60_ScriptVariableTable_ReadFromListField17000.cpp
// FUNCTION: 0x00704F60
void ScriptVariableTable::ReadFromListField17000(Gff4::StructReader *r, int create, bool flag)
{
    if (r->dataPtr)
    {
        Gff4::ListReader list;
        union {
            struct
            {
                Gff4::ValueRef ref;
            } value;
            Gff4::TemplateView view;
        };
        r->ReadList(&list, r->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::ScriptVarTable));
        if (list.first)
        {
            CScriptLocation loc;
            CScriptEvent ev;
            ScopedCommand cmd;
            ECBase::ECString name;
            ECBase::ECString strVal;
            unsigned int count = list.first ? *list.first : 0;
            unsigned int i = 0;
            if (count > 0)
            {
                unsigned char def = 0;
                do
                {
                    Gff4::StructReader element = list.GetStructElement(i);
                    Gff4::StructReader &e = element;
                    name = e.ReadWStringById(Gff4::FieldId::ScriptVarTableName, ECBase::ECString());
                    Gff4::TemplateView tv2;
                    Gff4::TemplateView tv1;
                    unsigned int tw;
                    void *f1 = e.GetTemplateView(&tv1)->FindFieldById(Gff4::FieldId::ScriptVarTableType);
                    unsigned char kind = e.ReadByte(f1, &def);
                    Gff4::Field *f = static_cast<Gff4::Field *>(
                        e.GetTemplateView(&tv2)->FindFieldById(Gff4::FieldId::ScriptVarTableValue));
                    unsigned int ty = *e.GetFieldTypeWord(&tw, f);
                    value.ref.offset = e.GetFieldRawDword(f);
                    value.ref.block = reinterpret_cast<Gff4::ValueBlock *>(e.image);
                    value.ref.imageSize = e.imageSize;
                    value.ref.type = ty;
                    RawScriptVariableKey keyStorage;
                    ScriptVariableKey &key = keyStorage.ref();
                    key.ScriptVariableKey_wstring(GetDword_0xD0(), &name, 1);
                    switch (kind)
                    {
                    case 1: {
                        unsigned int val = value.ref.ReadDword();
                        ForScript_SetLocalInt(&key, val, create, flag);
                        break;
                    }
                    case 2: {
                        float fv = value.ref.ReadFloat();
                        ForScript_SetLocalFloat(&key, fv, create, flag);
                        break;
                    }
                    case 3:
                        strVal = value.ref.ReadString();
                        ForScript_SetLocalString(&key, &strVal, create, flag);
                        break;
                    case 4:
                        ForScript_SetLocalObject(&key, ty == 4 ? value.ref.ReadDword() : -1, create, flag);
                        break;
                    case 6: {
                        unsigned int val = value.ref.ReadDword();
                        ForScript_SetLocalPlayer(&key, val, create, flag);
                        break;
                    }
                    case 12: {
                        ECBase::ECString res(AsRef(value.ref.ReadString()));
                        ForScript_SetLocalResource(&key, &res, create, flag);
                        break;
                    }
                    }
                    ++i;
                } while (i < count);
            }
        }
    }
}

// From src/Scripting/0x007053D0_ScriptVariableTable_ReadFromSaveFixedList.cpp
// FUNCTION: 0x007053D0
void ScriptVariableTable::ReadFromSaveFixedList(Gff4::BlockRef *save, int create, bool flag)
{
    if (save->block != 0)
    {
        Gff4::BlockRef fieldList;
        save->GetStructListField(&fieldList, Gff4::FieldId::ScriptVarTable);
        if (fieldList.block != 0)
        {
            CScriptLocation loc;
            CScriptEvent ev;
            ScopedCommand cmd;
            ECBase::ECString name;
            ECBase::ECString value;
            unsigned int count = fieldList.GetListCount();
            unsigned int i = 0;
            if (count > 0)
            {
                int def = 0;
                do
                {
                    Gff4::BlockRef elem;
                    fieldList.GetStructListElement(&elem, i);
                    {
                        const wchar_t *defaultValue = 0;
                        name = elem.GetStringById(Gff4::FieldId::ScriptVarTableName, AsString(defaultValue));
                    }
                    unsigned char kind =
                        elem.GetUInt8(Gff4::FieldId::ScriptVarTableType, reinterpret_cast<unsigned char *>(&def));
                    Gff4::RefOut ref = elem.GetGenericRefField(Gff4::FieldId::ScriptVarTableValue);
                    Gff4::GenericRef &gref = *reinterpret_cast<Gff4::GenericRef *>(&ref);
                    RawScriptVariableKey keyStorage;
                    ScriptVariableKey &key = keyStorage.ref();
                    key.ScriptVariableKey_wstring(GetDword_0xD0(), &name, 1);
                    switch (kind)
                    {
                    case 1: {
                        int v = gref.GetInt32();
                        ForScript_SetLocalInt(&key, v, create, flag);
                        break;
                    }
                    case 2: {
                        float f = gref.GetFloat();
                        ForScript_SetLocalFloat(&key, f, create, flag);
                        break;
                    }
                    case 3: {
                        value = gref.GetWideString();
                        ForScript_SetLocalString(&key, &value, create, flag);
                        break;
                    }
                    case 4: {
                        int v = gref.GetInt32();
                        ForScript_SetLocalObject(&key, v, create, flag);
                        break;
                    }
                    case 12: {
                        ECBase::ECString res(AsRef(gref.GetWideString()));
                        ForScript_SetLocalResource(&key, &res, create, flag);
                        break;
                    }
                    }
                    i = i + 1;
                } while (i < count);
            }
        }
    }
}

static __forceinline ECBase::ECString *VariableCopyValue(const ECBase::ECString &value)
{
    return const_cast<ECBase::ECString *>(&value);
}

// FUNCTION: 0x00705760
void ScriptVariableTable::CopyFrom(ScriptVariableTable *source)
{
    ECBase::ECDynArray<ScriptVariable> *bucket = source->byType;
    unsigned int index;
    int buckets = 13;
    int one = 1;
    do
    {
        index = 0;
        if (bucket->GetSize() > 0)
        {
            unsigned int offset = 0;
            do
            {
                ScriptVariable *first = bucket->RawFirst();
                const ScriptVariable *__restrict elem;
                if (first == 0 || static_cast<unsigned int volatile &>(index) >= bucket->Count())
                {
                    elem = &ECBase::ECDynArray<ScriptVariable>::s_default;
                }
                else
                {
                    elem = static_cast<ScriptVariable *volatile &>(bucket->RawFirstRef()) + offset;
                }
                ScriptVariable var;
                ScriptVariableNames *table = elem->id.table;
                unsigned int mode = elem->id.mode;
                var.id.table = table;
                var.id.mode = mode;
                // Copy the type and value payload, including the padding of its byte fields.
                memcpy(&var.type, &elem->type, sizeof(var) - sizeof(var.id));
                unsigned int typeByte = var.type;
                switch (typeByte)
                {
                case 1:
                    this->ForScript_SetLocalInt(&var.id, source->ForScript_GetLocalInt(&var.id), one, var.flag);
                    break;
                case 2:
                    this->ForScript_SetLocalFloat(&var.id, source->ForScript_GetLocalFloat(&var.id), one, var.flag);
                    break;
                case 3: {
                    this->ForScript_SetLocalString(
                        &var.id, VariableCopyValue(source->ForScript_GetLocalString(&var.id)), one, var.flag);
                    break;
                }
                case 4:
                    this->ForScript_SetLocalObject(&var.id, source->ForScript_GetLocalObject(&var.id), one, var.flag);
                    break;
                case 5:
                    this->ForScript_SetLocalLocation(&var.id, source->ForScript_GetLocalLocation(&var.id), one,
                                                     var.flag);
                    break;
                case 6:
                    this->ForScript_SetLocalPlayer(&var.id, source->ForScript_GetLocalPlayer(&var.id), one, var.flag);
                    break;
                case 8:
                    this->ForScript_SetLocalEvent(&var.id, source->ForScript_GetLocalEvent(&var.id), one, var.flag);
                    break;
                case 9:
                    this->ForScript_SetLocalCommand(&var.id, source->ForScript_GetLocalCommand(&var.id), one, var.flag);
                    break;
                case 10:
                    this->ForScript_SetLocalEffect(&var.id, source->ForScript_GetLocalEffect(&var.id), one, var.flag);
                    break;
                case 11:
                    this->ForScript_SetLocalItemProperty(&var.id, source->ForScript_GetLocalItemProperty(&var.id), one,
                                                         var.flag);
                    break;
                case 12: {
                    this->ForScript_SetLocalResource(
                        &var.id, VariableCopyValue(source->ForScript_GetLocalResource(&var.id)), one, var.flag);
                    break;
                }
                }
                index += one;
                ++offset;
            } while (index < bucket->GetSize());
        }
        ++bucket;
    } while ((buckets -= one) != 0);
}

extern unsigned int g_scriptVarTemplateSVI1;

extern unsigned int g_scriptVarTemplateSVF1;

extern unsigned int g_scriptVarTemplateSVS1;

extern unsigned int g_scriptVarTemplateSVO1;

extern unsigned int g_scriptVarTemplateSVR1;

typedef std::pair<unsigned int, unsigned int> IndexPair;

static __forceinline unsigned int ReadLabel(Gff4::BlockRef &ref)
{
    unsigned int word;
    return (*ref.ReadDword(&word) &= ~0x40000000u);
}

// FUNCTION: 0x00705A70
void ScriptVariableTable::WriteToSave(Gff4::BlockRef *saveStruct)
{
    if (!saveStruct->block)
        return;
    Gff4::BlockRef list;
    saveStruct->GetGenericListField(&list, Gff4::FieldId::ScriptVarTable);
    if (list.block)
    {
        ScriptVariable variable;
        Gff4::BlockRef element;
        ECBase::ECDynArray<IndexPair> missing(0);
        unsigned int idx;
        unsigned int slot = 0;
        do
        {
            idx = 0;
            if (byType[slot].GetSize() > 0)
            {
                do
                {
                    variable = byType[slot][idx];
                    if (variable.flag)
                    {
                        unsigned int j = 0;
                        unsigned int count = list.GetListCount();
                        if (count)
                        {
                            for (; j < count; ++j)
                            {
                                // The generic element carries the block and offset used by these BlockRef methods.
                                unsigned int fieldBuf[2];
                                list.GetGenericListElement(fieldBuf, j);
                                Gff4::BlockRef &generic = *reinterpret_cast<Gff4::BlockRef *>(fieldBuf);
                                {
                                    Gff4::Handle resolved;
                                    const Gff4::Handle *__restrict source = generic.ResolveStruct(&resolved);
                                    element.block = source->block;
                                    element.blockOffset = source->blockOffset;
                                    element.offset = source->typeWord;
                                }
                                const wchar_t *fallback;
                                if (element.block &&
                                    ReadLabel(generic) == GetSaveLabelForType((unsigned char)variable.type) &&
                                    variable.id.NameEquals_wstring(&element.GetStringById(
                                        Gff4::FieldId::ScriptVarTableName, AsString(fallback = 0))))
                                {
                                    WriteValueField(&variable, &element);
                                    goto nextVariable;
                                }
                            }
                        }
                        __declspec(align(8)) IndexPair p(slot, idx);
                        missing.push_back(p);
                    }
                nextVariable:
                    ++idx;
                } while (idx < byType[slot].GetSize());
            }
            ++slot;
        } while (slot < 13);
        if (!missing.IsEmpty())
        {
            unsigned int base = list.GetListCount();
            unsigned int extra = missing.InlineSize();
            list.ResizeList(extra + base);
            for (unsigned int i = 0; i < extra; ++i)
            {
                __declspec(align(8)) IndexPair p = missing[i];
                variable = byType[p.first][p.second];
                unsigned int fieldBuf[2];
                list.GetGenericListElement(fieldBuf, i + base);
                Gff4::BlockRef &generic = *reinterpret_cast<Gff4::BlockRef *>(fieldBuf);
                generic.NewStructBlock(GetSaveLabelForType((unsigned char)variable.type));
                {
                    Gff4::Handle resolved;
                    const Gff4::Handle *__restrict source = generic.ResolveStruct(&resolved);
                    element.block = source->block;
                    element.blockOffset = source->blockOffset;
                    element.offset = source->typeWord;
                }
                element.SetStringById(Gff4::FieldId::ScriptVarTableName, &variable.id.GetName());
                WriteValueField(&variable, &element);
            }
        }
    }
    else
    {
        WriteToSaveFixedList(saveStruct);
    }
}

// From src/Scripting/0x00705E90_ScriptVariableTable_ReadFromSave.cpp
// FUNCTION: 0x00705E90
void ScriptVariableTable::ReadFromSave(Gff4::BlockRef *save, int create, bool flag)
{
    if (!save->block)
        return;
    Gff4::BlockRef list;
    save->GetGenericListField(&list, Gff4::FieldId::ScriptVarTable);
    if (list.block)
    {
        CScriptLocation location;
        CScriptEvent event;
        ScopedCommand command;
        ECBase::ECString name;
        ECBase::ECString value;
        unsigned int count = list.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            struct
            {
                Gff4::Block *block;
                unsigned int offset;
            } generic;
            Gff4::Handle resolved;
            static_cast<Gff4::BlockRef *>(list.GetGenericListElement(&generic, i))->ResolveStruct(&resolved);
            Gff4::BlockRef &element = *reinterpret_cast<Gff4::BlockRef *>(&resolved);

            name = element.GetStringById(Gff4::FieldId::ScriptVarTableName, AsString((const wchar_t *)0));
            unsigned char type = GetTypeForSaveLabel(element.GetStructLabel());
            RawScriptVariableKey keyStorage;
            ScriptVariableKey &key = keyStorage.ref();
            key.ScriptVariableKey_wstring(GetDword_0xD0(), &name, 1);
            switch (type)
            {
            case 1: {
                unsigned int fallback = 0;
                int n = element.GetRawDword(Gff4::FieldId::ScriptVarTableValue, &fallback);
                ForScript_SetLocalInt(&key, n, create, flag);
                break;
            }
            case 2: {
                union {
                    unsigned int u;
                    float f;
                } fallback;
                fallback.u = 0;
                fallback.f = element.GetFloat(Gff4::FieldId::ScriptVarTableValue, fallback.f);
                ForScript_SetLocalFloat(&key, fallback.f, create, flag);
                break;
            }
            case 3:
                value = element.GetStringById(Gff4::FieldId::ScriptVarTableValue, AsString((const wchar_t *)0));
                ForScript_SetLocalString(&key, &value, create, flag);
                break;
            case 4: {
                unsigned int fallback = 0;
                unsigned int id = element.GetRawDword(Gff4::FieldId::ScriptVarTableValue, &fallback);
                ForScript_SetLocalObject(&key, id, create, flag);
                break;
            }
            case 12: {
                ECBase::ECString resource(
                    AsRef(element.GetStringById(Gff4::FieldId::ScriptVarTableValue, AsString((const wchar_t *)0))));
                ForScript_SetLocalResource(&key, &resource, create, flag);
                break;
            }
            }
        }
    }
    else
    {
        ReadFromSaveFixedList(save, create, flag);
    }
}
