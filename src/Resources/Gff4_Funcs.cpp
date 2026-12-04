#include <string.h>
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
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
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

// From src/Resources/0x00456140_Gff4_ReadStringPtrAt.cpp

namespace Gff4
{
struct SaveprofileTemplateArg
{
    Template *builder;
};
struct SaveprofileFileArg
{
    RootedFile *file;
};
int __fastcall DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file);
void *ReadStringPtrAt(void *base, int offset);
int __fastcall DefineSaveprofileAchievementStruct(void *context, SaveprofileFileArg arg);
unsigned int __cdecl DefineMapTravelPointStruct(void *builder);
unsigned int __cdecl DefinePlayerStruct(void *builder);
unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);
unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);
unsigned int __cdecl DefineModuleStruct(RootedFile *file);
int __fastcall DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file);
int __fastcall DefineSaveprofileAddinTokenStruct(void *context, SaveprofileFileArg arg);
int __fastcall DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file);
void __cdecl SwapMatrix4x4fArray(void *data, int count);
} // namespace Gff4

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x00456140
void *Gff4::ReadStringPtrAt(void *base, int offset)
{
    int v;
    memcpy(&v, static_cast<const char *>(base) + offset, sizeof(v));
    if (v != -1)
    {
        return static_cast<char *>(base) + v + 4;
    }
    return L"";
}

// From src/Resources/0x004753C0_Gff4_ReadChildString.cpp
namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);
}

// From src/Resources/0x004785E0_Gff4_ReadUint32.cpp
// Candidate for 0x004785E0 Gff4::ReadUint32. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

// From src/Resources/0x00487570_Gff4_DefineSaveprofileAddinStructFields.cpp
// Preserve the original nontrivial argument construction with the verified
// field layout.

namespace Gff4
{
} // namespace Gff4

// From
// src/Resources/0x004875F0_Gff4_DefineSaveprofileAddinTokenStructFields.cpp
namespace Gff4
{
// Retain the original nontrivial value-copy calling convention.

} // namespace Gff4

// From src/Resources/0x00487630_Gff4_DefineSaveprofileOfferStructFields.cpp
namespace Gff4
{

} // namespace Gff4

namespace Gff4
{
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
} // namespace Gff4

// From src/Resources/0x004D92C0_Gff4_GetPrimitiveSize.cpp
namespace Gff4
{
unsigned int GetPrimitiveSize(unsigned int type);
}

namespace Gff4
{
} // namespace Gff4

namespace Gff4
{
} // namespace Gff4

// From src/Resources/0x004EBCF0_Gff4_ReadDwordAt.cpp
// Candidate for 0x004EBCF0 Gff4::ReadDwordAt. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned int ReadDwordAt(void *base, unsigned int offset);
}

// From src/Resources/0x004EBD40_Gff4_ReadByte.cpp
// Candidate for 0x004EBD40 Gff4::ReadByte. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned char ReadByte(void *base, int fieldOffset);
}

// From src/Resources/0x00587F00_Gff4_CopyFloatVector3.cpp
namespace Gff4
{
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset);
}

// FUNCTION: 0x00587F00
namespace Gff4
{
inline __declspec(noinline) float *CopyFloatVector3(float *__restrict dst, const void *base, int offset)
{
    const char *b = (const char *)base;
    dst[0] = *(const float *)(b + offset);
    dst[1] = *(const float *)(b + offset + 4);
    dst[2] = *(const float *)(b + offset + 8);
    return dst;
}
} // namespace Gff4

float *dao_emit_Gff4_CopyFloatVector3(float *dst, const void *base, int offset)
{
    return Gff4::CopyFloatVector3(dst, base, offset);
}

// From src/Resources/0x00589CB0_Gff4_CopyFloatVector4At.cpp
namespace Gff4
{
} // namespace Gff4

// From src/Resources/0x00589CE0_Gff4_ReadFloatVector4At.cpp
namespace Gff4
{
} // namespace Gff4

// From src/Resources/0x0058C600_Gff4_ReadUInt16At.cpp
// Candidate for 0x0058C600 Gff4::ReadUInt16At. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned short ReadUInt16At(unsigned char *base, int offset);
}

// From src/Resources/0x0058C660_Gff4_ReadMatrix4At.cpp
namespace GraphicsStructures
{
void *__cdecl ReadMatrix4x4(void *out, unsigned char *base, int offset);
}

namespace Gff4
{
} // namespace Gff4

namespace Gff4
{
} // namespace Gff4

// From src/Resources/0x0058CA80_Gff4_ReadVector4At.cpp
namespace Gff4
{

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
    CGameObject::DefineObjectIdField(&t, file);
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

namespace Gff4
{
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
    CGameObject::DefineObjectIdField(&t, schemaBuilder);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinName, kFieldTypeTlkString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinTag, kFieldTypeString);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinLastState, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinRecentlyActivated, kFieldTypeSint8);
    AddFieldInline(t, Gff4::FieldId::SavegameWorldmapMapPinActivatedPreviously, kFieldTypeSint8);
    return schemaBuilder->AddTemplate(&t);
}

} // namespace Gff4
