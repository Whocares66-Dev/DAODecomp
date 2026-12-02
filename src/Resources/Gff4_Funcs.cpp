#include "Math/PointUA4f.h"
#include "SmartData/Attribute.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "ScriptVariableTable.h"
#include "CGameObject.h"
#include "MapObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
template <> ECBase::ECDynArray<Gff4::Field>::ECDynArray(unsigned int);
// FUNCTION: 0x004860C0 Gff4::Template::Template
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"
#include "ECBase/ECString.h"
#include "Gff4/FieldIds.h"

// GFF4 primitive field type codes (low 16 bits of a type word).
namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};
} // namespace

// The byte at an offset into a GFF4 image.
static __forceinline char *GffBytesAt(void *base, int offset)
{
    return (char *)base + offset;
}

// From src/Resources/0x00456140_Gff4_ReadStringPtrAt.cpp
extern wchar_t DAT_00adef14[];

namespace Gff4
{
int __fastcall DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file);
void *ReadStringPtrAt(void *base, int offset);
int __fastcall DefineSaveprofileAchievementStruct(void *context, void *, RootedFile *file);
unsigned int __cdecl DefineMapTravelPointStruct(void *builder);
unsigned int __cdecl DefinePlayerStruct(void *builder);
unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);
unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);
unsigned int __cdecl DefineModuleStruct(RootedFile *file);
int __fastcall DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file);
int __fastcall DefineSaveprofileAddinTokenStruct(void *context, void *, RootedFile *file);
int __fastcall DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file);
} // namespace Gff4

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x00456140
void *Gff4::ReadStringPtrAt(void *base, int offset)
{
    int v = *(int *)GffBytesAt(base, offset);
    if (v != -1)
    {
        return (char *)base + v + 4;
    }
    return DAT_00adef14;
}

// From src/Resources/0x004753C0_Gff4_ReadChildString.cpp
namespace Gff4
{
void *__cdecl ReadChildString(void *out, void *block, unsigned int offset);
}

// FUNCTION: 0x004753C0
void *__cdecl Gff4::ReadChildString(void *out, void *block, unsigned int offset)
{
    Gff4::Block *volatile local = 0;
    local = 0;
    Gff4::Block *b = (Gff4::Block *)block;
    if (b->FindChild(offset, (Gff4::Block **)&local))
    {
        StringTable::GetStringAtOffset(out, local, 0);
        return out;
    }
    static_cast<ECBase::ECString *>(out)->ECString::ECString();
    return out;
}

// From src/Resources/0x004785E0_Gff4_ReadUint32.cpp
// Candidate for 0x004785E0 Gff4::ReadUint32. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// FUNCTION: 0x004785E0
namespace Gff4
{
unsigned int ReadUint32(void *block, unsigned int offset)
{
    return *(unsigned int *)(offset + (int)((Block *)block)->data);
}
} // namespace Gff4

// From src/Resources/0x00487570_Gff4_DefineSaveprofileAddinStructFields.cpp
// Preserve the original nontrivial argument construction with the verified
// field layout.

// FUNCTION: 0x00487570
void __stdcall DefineSaveprofileAddinStructFields(void *builder, void *file)
{
    Gff4::Template *t = (Gff4::Template *)builder;
    typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*ConstructedAddFieldMethod)(unsigned int, Gff4::FieldType);
    ConstructedAddFieldMethod addField =
        reinterpret_cast<ConstructedAddFieldMethod>(static_cast<AddFieldMethod>(&Gff4::Template::AddField));
    (t->*addField)(Gff4::FieldId::SaveprofileContentName, Gff4::FieldType(kFieldTypeString));
    (t->*addField)(Gff4::FieldId::SaveprofileContentToken, Gff4::FieldType(kFieldTypeString));
    (t->*addField)(Gff4::FieldId::SaveprofileContentUser, Gff4::FieldType(kFieldTypeString));
    (t->*addField)(Gff4::FieldId::SaveprofileContentEnabled, Gff4::FieldType(kFieldTypeUint8));
    (t->*addField)(Gff4::FieldId::SaveprofileContentShown, Gff4::FieldType(kFieldTypeUint8));
}

// From
// src/Resources/0x004875F0_Gff4_DefineSaveprofileAddinTokenStructFields.cpp
namespace Gff4
{
// Retain the original nontrivial value-copy calling convention.

// FUNCTION: 0x004875F0
void __stdcall DefineSaveprofileAddinTokenStructFields(Template *builder, void *file)
{
    typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
    typedef void (Template::*AddFieldArgumentMethod)(unsigned int, Gff4::FieldType);
    AddFieldArgumentMethod addField =
        reinterpret_cast<AddFieldArgumentMethod>(static_cast<AddFieldMethod>(&Template::AddField));
    Gff4::FieldType a(kFieldTypeString);
    (builder->*addField)(Gff4::FieldId::SaveprofileContentName, a);
    Gff4::FieldType b(kFieldTypeString);
    (builder->*addField)(Gff4::FieldId::SaveprofileContentToken, b);
}
} // namespace Gff4

// From src/Resources/0x00487630_Gff4_DefineSaveprofileOfferStructFields.cpp
namespace Gff4
{

// FUNCTION: 0x00487630
void __stdcall DefineSaveprofileOfferStructFields(Template *builder, void *file)
{
    typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
    typedef void (Template::*AddTypeWordMethod)(unsigned int, TypeWord);
    AddTypeWordMethod addField = reinterpret_cast<AddTypeWordMethod>(static_cast<AddFieldMethod>(&Template::AddField));
    (builder->*addField)(Gff4::FieldId::SaveprofileContentName, TypeWord(kFieldTypeString));
    (builder->*addField)(Gff4::FieldId::SaveprofileContentShown, TypeWord(kFieldTypeUint8));
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x00487670
int __stdcall DefineSaveprofileProfileStructFields(void *builder, void *file)
{
    Gff4::Template *t = (Gff4::Template *)builder;
    t->AddField(Gff4::FieldId::SaveprofileAccountName, Gff4::FieldType(kFieldTypeString));
    t->AddField(Gff4::FieldId::SaveprofileLocalAchievementData, Gff4::FieldType(0x80000000));
    return ((Gff4::RootedFile *)file)->AddTemplate(builder);
}
} // namespace Gff4

// From
// src/Resources/0x004876B0_Gff4_DefineSaveprofileAchievementStructFields.cpp
namespace Gff4
{
namespace
{
// Preserve the original argument construction ABI using the verified field
// value.
}
// FUNCTION: 0x004876B0
void __stdcall DefineSaveprofileAchievementStructFields(void *builder, void *file)
{
    Gff4::Template *t = (Gff4::Template *)builder;
    typedef void (Template::*VerifiedAddField)(unsigned int, FieldType);
    typedef void (Template::*ConstructedAddField)(unsigned int, Gff4::FieldType);
    ConstructedAddField addField =
        reinterpret_cast<ConstructedAddField>(static_cast<VerifiedAddField>(&Template::AddField));
    (t->*addField)(Gff4::FieldId::SaveprofileAchievementID, Gff4::FieldType(kFieldTypeUint32));
    (t->*addField)(Gff4::FieldId::SaveprofileAchievementNew, Gff4::FieldType(kFieldTypeUint32));
    (t->*addField)(Gff4::FieldId::SaveprofileAchievementOnline, Gff4::FieldType(kFieldTypeUint32));
    (t->*addField)(Gff4::FieldId::SaveprofileAchievementCount, Gff4::FieldType(kFieldTypeUint32));
    (t->*addField)(Gff4::FieldId::SaveprofileAchievementDate, Gff4::FieldType(kFieldTypeString));
}
} // namespace Gff4

// From src/Resources/0x004D92C0_Gff4_GetPrimitiveSize.cpp
namespace Gff4
{
unsigned int GetPrimitiveSize(unsigned int type);
}

// FUNCTION: 0x00488F80
int __fastcall Gff4::DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file)
{
    Template t(0x4e494441);
    typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
    reinterpret_cast<DefineFields>(&DefineSaveprofileAddinStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489020
int __fastcall Gff4::DefineSaveprofileAddinTokenStruct(void *context, void *, RootedFile *file)
{
    Template t(0x54444441);
    typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
    reinterpret_cast<DefineFields>(&DefineSaveprofileAddinTokenStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x004890C0
int __fastcall Gff4::DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file)
{
    Template t(0x5246464f);
    typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
    reinterpret_cast<DefineFields>(&DefineSaveprofileOfferStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489160
int __fastcall Gff4::DefineSaveprofileAchievementStruct(void *context, void *, RootedFile *file)
{
    Template t(0x56484341);
    typedef void(__thiscall * DefineFields)(void *, void *, void *);
    ((DefineFields)DefineSaveprofileAchievementStructFields)(context, &t, file);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489AE0
int __fastcall Gff4::DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file)
{
    typedef int(__thiscall * DefineSchema)(void *, RootedFile *);
    unsigned int token = reinterpret_cast<DefineSchema>(&DefineSaveprofileAddinTokenStruct)(context, file);
    unsigned int achievement = reinterpret_cast<DefineSchema>(&DefineSaveprofileAchievementStruct)(context, file);
    Template t(0x464f5250);
    typedef int(__thiscall * DefineFields)(void *, Template *, RootedFile *);
    reinterpret_cast<DefineFields>(&DefineSaveprofileProfileStructFields)(context, &t, file);
    AddFieldInline(t, Gff4::FieldId::SaveprofileAchievementList, achievement | 0xc0000000);
    AddFieldInline(t, Gff4::FieldId::SaveprofileAddinTokenList, token | 0xc0000000);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x004D92C0
unsigned int __cdecl Gff4::GetPrimitiveSize(unsigned int type)
{
    switch (type)
    {
    case kFieldTypeUint8:
        return 1;
    case kFieldTypeSint8:
        return 1;
    case kFieldTypeUint16:
        return 2;
    case kFieldTypeSint16:
        return 2;
    case kFieldTypeUint64:
        return 8;
    case kFieldTypeSint64:
        return 8;
    case kFieldTypeFloat64:
        return 8;
    case kFieldTypeTlkString:
        return 8;
    case kFieldTypeVector3f:
        return 0x10;
    case kFieldTypeVector4f:
        return 0x10;
    case kFieldTypeQuaternionf:
        return 0x10;
    case kFieldTypeColor4f:
        return 0x10;
    case kFieldTypeMatrix4x4f:
        return 0x40;
    default:
        return 4;
    }
}

namespace Gff4
{
// FUNCTION: 0x004D9340
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type)
{
    switch (type)
    {
    case kFieldTypeUint8:
        return 1;
    case kFieldTypeSint8:
        return 1;
    case kFieldTypeUint16:
        return 2;
    case kFieldTypeSint16:
        return 2;
    case kFieldTypeUint32:
        return 4;
    case kFieldTypeSint32:
        return 4;
    case kFieldTypeUint64:
        return 8;
    case kFieldTypeSint64:
        return 8;
    case kFieldTypeFloat32:
        return 4;
    case kFieldTypeFloat64:
        return 8;
    case kFieldTypeVector3f:
        return 16;
    case 11:
        return 4;
    case kFieldTypeVector4f:
        return 16;
    case kFieldTypeQuaternionf:
        return 16;
    case kFieldTypeString:
        return 4;
    case kFieldTypeColor4f:
        return 16;
    case kFieldTypeMatrix4x4f:
        return 16;
    case kFieldTypeTlkString:
        return 4;
    }
    return 4;
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x004D9E70
bool __stdcall StructTypesMatch(void *fileA, unsigned int typeA, void *fileB, unsigned int typeB)
{
    bool result = false;
    do
    {
        unsigned char hiA = (unsigned char)(typeA >> 30);
        if ((hiA & 1) == 0)
        {
            break;
        }
        unsigned char hiB = (unsigned char)(typeB >> 30);
        if ((hiB & 1) == 0)
        {
            break;
        }
        if (((typeA & 0xffff) != 0) || ((typeB & 0xffff) != 0))
        {
            Gff4::TemplateView a;
            Gff4::TemplateView b;
            ((File *)fileA)->GetTemplateView(&a, typeA & 0xffff);
            ((File *)fileB)->GetTemplateView(&b, typeB & 0xffff);
            int la = a.GetLabel();
            int lb = b.GetLabel();
            if (la == -1)
            {
                break;
            }
            if (lb == -1)
            {
                break;
            }
            if (la != lb)
            {
                break;
            }
        }
        result = true;
    } while (0);
    return result;
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x004DA870
bool __stdcall TranslateStructType(void *srcFile, unsigned int typeWord, void *dstFile, unsigned int *out)
{
    bool ok = true;
    if ((typeWord & 0xffff) == 0)
    {
        *out = typeWord;
    }
    else
    {
        TemplateView buf;
        ((File *)srcFile)->GetTemplateView(&buf, typeWord & 0xffff);
        unsigned int label = (unsigned int)buf.GetLabel();
        unsigned int r = (unsigned int)((File *)dstFile)->FindTemplateByLabel(label);
        if (r != 0xffffffff)
        {
            *out = (r & 0xffff) | typeWord;
        }
        else
        {
            ok = false;
        }
    }
    return ok;
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x004EBCA0
void *ReadStringAt(void *out, void *base, unsigned int offset)
{
    volatile int z = 0;
    ECBase::ECString *o = (ECBase::ECString *)out;
    const wchar_t *s;
    if (offset != 0xffffffff)
    {
        s = (wchar_t *)((char *)base + offset + 4);
    }
    else
    {
        s = DAT_00adef14;
    }
    o->ECBase::ECString::ECString(s);
    return out;
}
} // namespace Gff4

// From src/Resources/0x004EBCF0_Gff4_ReadDwordAt.cpp
// Candidate for 0x004EBCF0 Gff4::ReadDwordAt. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned int ReadDwordAt(void *base, unsigned int offset);
}

// FUNCTION: 0x004EBCF0
unsigned int Gff4::ReadDwordAt(void *base, unsigned int offset)
{
    return *(unsigned int *)GffBytesAt(base, offset);
}

// From src/Resources/0x004EBD00_Gff4_ReadWString.cpp
// FUNCTION: 0x004EBD00
namespace Gff4
{
void *__cdecl ReadWString(void *out, void *base, int fieldOffset)
{
    volatile int zero = 0;
    ReadStringAt(out, base, *(unsigned int *)GffBytesAt(base, fieldOffset));
    return out;
}
} // namespace Gff4

// From src/Resources/0x004EBD30_Gff4_ReadFloat.cpp
// Candidate for 0x004EBD30 Gff4::ReadFloat. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
float ReadFloat(void *base, int fieldOffset);
}

// FUNCTION: 0x004EBD30
namespace Gff4
{
float ReadFloat(void *base, int fieldOffset)
{
    return *(float *)GffBytesAt(base, fieldOffset);
}
} // namespace Gff4

// From src/Resources/0x004EBD40_Gff4_ReadByte.cpp
// Candidate for 0x004EBD40 Gff4::ReadByte. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned char ReadByte(void *base, int fieldOffset);
}

// FUNCTION: 0x004EBD40
unsigned char Gff4::ReadByte(void *base, int fieldOffset)
{
    return *(unsigned char *)GffBytesAt(base, fieldOffset);
}

// From src/Resources/0x00587F00_Gff4_CopyFloatVector3.cpp
namespace Gff4
{
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset);
}

// FUNCTION: 0x00587F00
namespace Gff4
{
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset)
{
    const char *b = (const char *)base;
    dst[0] = *(const float *)(b + offset);
    dst[1] = *(const float *)(b + offset + 4);
    dst[2] = *(const float *)(b + offset + 8);
    return dst;
}
} // namespace Gff4

// From src/Resources/0x00589CB0_Gff4_CopyFloatVector4At.cpp
namespace Gff4
{
// FUNCTION: 0x00589CB0
Math::PointUA4f CopyFloatVector4At(void *data, int offset)
{
    const char *base = static_cast<const char *>(data);
    return Math::PointUA4f(
        *reinterpret_cast<const float *>(base + offset), *reinterpret_cast<const float *>(base + offset + 4),
        *reinterpret_cast<const float *>(base + offset + 8), *reinterpret_cast<const float *>(base + offset + 12));
}
} // namespace Gff4

// From src/Resources/0x00589CE0_Gff4_ReadFloatVector4At.cpp
namespace Gff4
{
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

// FUNCTION: 0x00589CE0
void *__cdecl ReadFloatVector4At(void *out, void *data, int offset)
{
    CopyFloatVector4At(out, data, offset);
    return out;
}
} // namespace Gff4

// From src/Resources/0x0058C600_Gff4_ReadUInt16At.cpp
// Candidate for 0x0058C600 Gff4::ReadUInt16At. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset);
}

// FUNCTION: 0x0058C600
namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset)
{
    return *(unsigned short *)(base + offset);
}
} // namespace Gff4

// From src/Resources/0x0058C660_Gff4_ReadMatrix4At.cpp
namespace GraphicsStructures
{
void *__cdecl ReadMatrix4x4(void *out, unsigned char *base, int offset);
}

namespace Gff4
{
// FUNCTION: 0x0058C660
void *__cdecl ReadMatrix4At(void *out, unsigned char *base, int offset)
{
    GraphicsStructures::ReadMatrix4x4(out, base, offset);
    return out;
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x0058C680
void *CopyVector4At(void *out, unsigned char *base, int offset)
{
    unsigned int *dst = static_cast<unsigned int *>(out);
    const unsigned int *src = reinterpret_cast<const unsigned int *>(base + offset);
    dst[0] = src[0];
    dst[1] = src[1];
    unsigned int z = src[2];
    unsigned int w = src[3];
    dst[3] = w;
    dst[2] = z;
    return out;
}
} // namespace Gff4

// From src/Resources/0x0058CA80_Gff4_ReadVector4At.cpp
namespace Gff4
{

// FUNCTION: 0x0058CA80
void *__cdecl ReadVector4At(void *out, unsigned char *base, int offset)
{
    CopyVector4At(out, base, offset);
    return out;
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x005FE6A0
void *CopyVector3(void *out, void *file, unsigned int offset)
{
    float *src = (float *)(static_cast<char *>(static_cast<Block *>(file)->data) + offset);
    float *dst = (float *)out;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    return out;
}
} // namespace Gff4

// FUNCTION: 0x00602EF0
unsigned int __cdecl Gff4::DefineModuleStruct(RootedFile *file)
{
    Template t(0x55444f4d);
    reinterpret_cast<void(__cdecl *)(Gff4::Template *, Gff4::RootedFile *)>(&CGameObject::DefineObjectIdField)(&t,
                                                                                                               file);
    AddFieldInline(t, Gff4::FieldId::SavegameCampaignResource, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryAreaList, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryArea, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryPosition, kFieldTypeVector3f);
    AddFieldInline(t, Gff4::FieldId::CampaignCIFEntryOrientation, kFieldTypeVector3f);
    AddFieldInline(t, Gff4::FieldId::SavegameCreatureTimeBeforeDecay, kFieldTypeSint32);
    ScriptVariableTable::DefineSaveStruct(&t, file);
    GroupHostility::Save(&t, file);
    AddFieldInline(t, Gff4::FieldId::SavegameJournal, Journal::DefineSaveStruct(file) | 0x40000000);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmap, DefineWorldMapStruct(file) | 0x40000000);
    AddFieldInline(t, Gff4::FieldId::SavegamePlotActions, ArmyControl::SaveSchema(file) | 0x40000000);
    CAmbientDialogManager::DefineSaveStruct(&t, file);
    return file->AddTemplate(&t);
}

// From src/Resources/0x00A2A430_Gff4_SwapPrimitiveArray.cpp
void __cdecl FUN_004E9AD0(short *data, int count);
void __cdecl FUN_004E9A90(int *data, int count);
void __cdecl FUN_004E9A50(long long *data, int count);
void __cdecl FUN_004E9A90(float *data, int count);
void __cdecl FUN_004E9A50(double *data, int count);

namespace Gff4
{
void __cdecl SwapMatrix4x4fArray(void *data, int count);

// FUNCTION: 0x0069E170
unsigned int __cdecl DefinePlayerStruct(void *builder)
{
    Template t(0x52594c50);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerCharChar, SaveSchema::MakeCRP1Template(builder) | 0x60000000);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerMapZoom, kFieldTypeFloat32);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerMapLegend, kFieldTypeUint8);
    AddFieldInline(t, Gff4::FieldId::SavegamePlayerTimePlayed, kFieldTypeSint32);
    return ((RootedFile *)builder)->AddTemplate(&t);
}

// FUNCTION: 0x00701C10
unsigned int __cdecl DefineWorldMapStruct(RootedFile *schemaBuilder)
{
    unsigned int w = MapObject::SaveTemplate(schemaBuilder);
    Template t(0x444c5257);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapPrimaryMap, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapSecondaryMap, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapList, w | 0xc0000000);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapGUIStatus, kFieldTypeUint32);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapLastPinClicked, kFieldTypeUint32);
    return schemaBuilder->AddTemplate(&t);
}

// FUNCTION: 0x007C7420
unsigned int __cdecl DefineMapTravelPointStruct(void *builder)
{
    Gff4::Template local(0x5250414d);
    AddFieldInline(local, Gff4::FieldId::SavegameWorldmapTravelPointPosX, kFieldTypeFloat32);
    AddFieldInline(local, Gff4::FieldId::SavegameWorldmapTravelPointPosY, kFieldTypeFloat32);
    return ((Gff4::RootedFile *)builder)->AddTemplate(&local);
}

// FUNCTION: 0x007F81A0
unsigned int __cdecl DefineMapLocationStruct(RootedFile *schemaBuilder)
{
    Template t(0x4c50414d);
    reinterpret_cast<void(__cdecl *)(void *, void *)>(&CGameObject::DefineObjectIdField)(&t, schemaBuilder);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinName, kFieldTypeTlkString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinTag, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinLastState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, kFieldTypeSint8);
    return schemaBuilder->AddTemplate(&t);
}

// FUNCTION: 0x00A2A430
void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count)
{
    switch (type)
    {
    case kFieldTypeUint16:
        Endian::SwapUInt16Array(data, count);
        return;
    case kFieldTypeSint16:
        FUN_004E9AD0(static_cast<short *>(data), count);
        return;
    case kFieldTypeUint32:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeSint32:
        FUN_004E9A90(static_cast<int *>(data), count);
        return;
    case kFieldTypeUint64:
        Endian::SwapUInt64Array(data, count);
        return;
    case kFieldTypeSint64:
        FUN_004E9A50(static_cast<long long *>(data), count);
        return;
    case kFieldTypeFloat32:
        FUN_004E9A90(static_cast<float *>(data), count);
        return;
    case kFieldTypeFloat64:
        FUN_004E9A50(static_cast<double *>(data), count);
        return;
    case kFieldTypeVector3f:
        Endian::SwapVector3Array(data, count);
        return;
    case kFieldTypeVector4f:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeQuaternionf:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeColor4f:
        Endian::SwapColorArray(data, count);
        return;
    case kFieldTypeMatrix4x4f:
        SwapMatrix4x4fArray(data, count);
        return;
    case kFieldTypeString:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeTlkString:
        Endian::SwapUInt32Array(data, count * 2);
        return;
    }
}
} // namespace Gff4
