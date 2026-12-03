#include "Gff4/Template.h"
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

// From src/Resources/0x00456140_Gff4_ReadStringPtrAt.cpp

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


// From src/Resources/0x004753C0_Gff4_ReadChildString.cpp
namespace Gff4
{
void *__cdecl ReadChildString(void *out, void *block, unsigned int offset);
}


// From src/Resources/0x004785E0_Gff4_ReadUint32.cpp
// Candidate for 0x004785E0 Gff4::ReadUint32. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.


// From src/Resources/0x00487570_Gff4_DefineSaveprofileAddinStructFields.cpp
// Preserve the original nontrivial argument construction with the verified
// field layout.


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



// From src/Resources/0x004EBD30_Gff4_ReadFloat.cpp
// Candidate for 0x004EBD30 Gff4::ReadFloat. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
float ReadFloat(void *base, int fieldOffset);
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


// From src/Resources/0x00589CB0_Gff4_CopyFloatVector4At.cpp
namespace Gff4
{
} // namespace Gff4

// From src/Resources/0x00589CE0_Gff4_ReadFloatVector4At.cpp
namespace Gff4
{
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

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
} // namespace Gff4


// From src/Resources/0x00A2A430_Gff4_SwapPrimitiveArray.cpp
void __cdecl FUN_004E9AD0(short *data, int count);
void __cdecl FUN_004E9A90(int *data, int count);
void __cdecl FUN_004E9A50(long long *data, int count);
void __cdecl FUN_004E9A90(float *data, int count);
void __cdecl FUN_004E9A50(double *data, int count);

namespace Gff4
{
void __cdecl SwapMatrix4x4fArray(void *data, int count);





} // namespace Gff4
