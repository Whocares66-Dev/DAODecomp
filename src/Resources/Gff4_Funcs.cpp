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
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"
#include "ECBase/ECString.h"

// From src/Resources/0x00456140_Gff4_ReadStringPtrAt.cpp
extern wchar_t DAT_00adef14[];

namespace Gff4 {
int __fastcall DefineSaveprofileProfileStruct(void *context, void *,
                                              RootedFile *file);
void *ReadStringPtrAt(void *base, int offset);
int __fastcall DefineSaveprofileAchievementStruct(void *context, void *,
                                                  RootedFile *file);
unsigned int __cdecl DefineMapTravelPointStruct(void *builder);
unsigned int __cdecl DefinePlayerStruct(void *builder);
unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);
unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);
unsigned int __cdecl DefineModuleStruct(RootedFile *file);
int __fastcall DefineSaveprofileAddinStruct(void *context, void *,
                                            RootedFile *file);
int __fastcall DefineSaveprofileAddinTokenStruct(void *context, void *,
                                                 RootedFile *file);
int __fastcall DefineSaveprofileOfferStruct(void *context, void *,
                                            RootedFile *file);
} // namespace Gff4

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id,
                                         unsigned int value) {
  t.AddField(id, Gff4::FieldType(value));
}

// FUNCTION: 0x00456140
void *Gff4::ReadStringPtrAt(void *base, int offset) {
  int v = *(int *)((char *)base + offset);
  if (v != -1) {
    return (char *)base + v + 4;
  }
  return DAT_00adef14;
}

// From src/Resources/0x004753C0_Gff4_ReadChildString.cpp
namespace Gff4 {
void *__cdecl ReadChildString(void *out, void *block, unsigned int offset);
}

// FUNCTION: 0x004753C0
void *__cdecl Gff4::ReadChildString(void *out, void *block,
                                    unsigned int offset) {
  Gff4::Block *volatile local = 0;
  local = 0;
  Gff4::Block *b = (Gff4::Block *)block;
  if (b->FindChild(offset, (Gff4::Block **)&local)) {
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
namespace Gff4 {
unsigned int ReadUint32(void *block, unsigned int offset) {
  return *(unsigned int *)(offset + (int)((Block *)block)->data);
}
} // namespace Gff4

// From src/Resources/0x00487570_Gff4_DefineSaveprofileAddinStructFields.cpp
// Preserve the original nontrivial argument construction with the verified
// field layout.

// FUNCTION: 0x00487570
void __stdcall DefineSaveprofileAddinStructFields(void *builder, void *file) {
  Gff4::Template *t = (Gff4::Template *)builder;
  typedef void (Gff4::Template::*AddFieldMethod)(unsigned int, Gff4::FieldType);
  typedef void (Gff4::Template::*ConstructedAddFieldMethod)(unsigned int,
                                                            Gff4::FieldType);
  ConstructedAddFieldMethod addField =
      reinterpret_cast<ConstructedAddFieldMethod>(
          static_cast<AddFieldMethod>(&Gff4::Template::AddField));
  (t->*addField)(0x65f6, Gff4::FieldType(0xe));
  (t->*addField)(0x65f9, Gff4::FieldType(0xe));
  (t->*addField)(0x65fa, Gff4::FieldType(0xe));
  (t->*addField)(0x65f8, Gff4::FieldType(0));
  (t->*addField)(0x65f7, Gff4::FieldType(0));
}

// From
// src/Resources/0x004875F0_Gff4_DefineSaveprofileAddinTokenStructFields.cpp
namespace Gff4 {
// Retain the original nontrivial value-copy calling convention.

// FUNCTION: 0x004875F0
void __stdcall DefineSaveprofileAddinTokenStructFields(Template *builder,
                                                       void *file) {
  typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
  typedef void (Template::*AddFieldArgumentMethod)(unsigned int,
                                                   Gff4::FieldType);
  AddFieldArgumentMethod addField = reinterpret_cast<AddFieldArgumentMethod>(
      static_cast<AddFieldMethod>(&Template::AddField));
  Gff4::FieldType a(0xe);
  (builder->*addField)(0x65f6, a);
  Gff4::FieldType b(0xe);
  (builder->*addField)(0x65f9, b);
}
} // namespace Gff4

// From src/Resources/0x00487630_Gff4_DefineSaveprofileOfferStructFields.cpp
namespace Gff4 {

// FUNCTION: 0x00487630
void __stdcall DefineSaveprofileOfferStructFields(Template *builder,
                                                  void *file) {
  typedef void (Template::*AddFieldMethod)(unsigned int, FieldType);
  typedef void (Template::*AddTypeWordMethod)(unsigned int, TypeWord);
  AddTypeWordMethod addField = reinterpret_cast<AddTypeWordMethod>(
      static_cast<AddFieldMethod>(&Template::AddField));
  (builder->*addField)(0x65f6, TypeWord(0xe));
  (builder->*addField)(0x65f7, TypeWord(0));
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x00487670
int __stdcall DefineSaveprofileProfileStructFields(void *builder, void *file) {
  Gff4::Template *t = (Gff4::Template *)builder;
  t->AddField(0x6594, Gff4::FieldType(0xe));
  t->AddField(0x6595, Gff4::FieldType(0x80000000));
  return ((Gff4::RootedFile *)file)->AddTemplate(builder);
}
} // namespace Gff4

// From
// src/Resources/0x004876B0_Gff4_DefineSaveprofileAchievementStructFields.cpp
namespace Gff4 {
namespace {
// Preserve the original argument construction ABI using the verified field
// value.
}
// FUNCTION: 0x004876B0
void __stdcall DefineSaveprofileAchievementStructFields(void *builder,
                                                        void *file) {
  Gff4::Template *t = (Gff4::Template *)builder;
  typedef void (Template::*VerifiedAddField)(unsigned int, FieldType);
  typedef void (Template::*ConstructedAddField)(unsigned int, Gff4::FieldType);
  ConstructedAddField addField = reinterpret_cast<ConstructedAddField>(
      static_cast<VerifiedAddField>(&Template::AddField));
  (t->*addField)(0x6597, Gff4::FieldType(4));
  (t->*addField)(0x6598, Gff4::FieldType(4));
  (t->*addField)(0x6599, Gff4::FieldType(4));
  (t->*addField)(0x659a, Gff4::FieldType(4));
  (t->*addField)(0x659b, Gff4::FieldType(0xe));
}
} // namespace Gff4

// From src/Resources/0x004D92C0_Gff4_GetPrimitiveSize.cpp
namespace Gff4 {
unsigned int GetPrimitiveSize(unsigned int type);
}

// FUNCTION: 0x00488F80
int __fastcall Gff4::DefineSaveprofileAddinStruct(void *context, void *,
                                                  RootedFile *file) {
  Template t(0x4e494441);
  typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
  reinterpret_cast<DefineFields>(&DefineSaveprofileAddinStructFields)(context,
                                                                      &t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x00489020
int __fastcall Gff4::DefineSaveprofileAddinTokenStruct(void *context, void *,
                                                       RootedFile *file) {
  Template t(0x54444441);
  typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
  reinterpret_cast<DefineFields>(&DefineSaveprofileAddinTokenStructFields)(
      context, &t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x004890C0
int __fastcall Gff4::DefineSaveprofileOfferStruct(void *context, void *,
                                                  RootedFile *file) {
  Template t(0x5246464f);
  typedef void(__thiscall * DefineFields)(void *, Template *, RootedFile *);
  reinterpret_cast<DefineFields>(&DefineSaveprofileOfferStructFields)(context,
                                                                      &t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x00489160
int __fastcall Gff4::DefineSaveprofileAchievementStruct(void *context, void *,
                                                        RootedFile *file) {
  Template t(0x56484341);
  typedef void(__thiscall * DefineFields)(void *, void *, void *);
  ((DefineFields)DefineSaveprofileAchievementStructFields)(context, &t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x00489AE0
int __fastcall Gff4::DefineSaveprofileProfileStruct(void *context, void *,
                                                    RootedFile *file) {
  typedef int(__thiscall * DefineSchema)(void *, RootedFile *);
  unsigned int token = reinterpret_cast<DefineSchema>(
      &DefineSaveprofileAddinTokenStruct)(context, file);
  unsigned int achievement = reinterpret_cast<DefineSchema>(
      &DefineSaveprofileAchievementStruct)(context, file);
  Template t(0x464f5250);
  typedef int(__thiscall * DefineFields)(void *, Template *, RootedFile *);
  reinterpret_cast<DefineFields>(&DefineSaveprofileProfileStructFields)(
      context, &t, file);
  AddFieldInline(t, 0x6596, achievement | 0xc0000000);
  AddFieldInline(t, 0x65ff, token | 0xc0000000);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x004D92C0
unsigned int __cdecl Gff4::GetPrimitiveSize(unsigned int type) {
  switch (type) {
  case 0:
    return 1;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 2;
  case 6:
    return 8;
  case 7:
    return 8;
  case 9:
    return 8;
  case 0x11:
    return 8;
  case 10:
    return 0x10;
  case 0xc:
    return 0x10;
  case 0xd:
    return 0x10;
  case 0xf:
    return 0x10;
  case 0x10:
    return 0x40;
  default:
    return 4;
  }
}

namespace Gff4 {
// FUNCTION: 0x004D9340
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type) {
  switch (type) {
  case 0:
    return 1;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 2;
  case 4:
    return 4;
  case 5:
    return 4;
  case 6:
    return 8;
  case 7:
    return 8;
  case 8:
    return 4;
  case 9:
    return 8;
  case 10:
    return 16;
  case 11:
    return 4;
  case 12:
    return 16;
  case 13:
    return 16;
  case 14:
    return 4;
  case 15:
    return 16;
  case 16:
    return 16;
  case 17:
    return 4;
  }
  return 4;
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x004D9E70
bool __stdcall StructTypesMatch(void *fileA, unsigned int typeA, void *fileB,
                                unsigned int typeB) {
  bool result = false;
  do {
    unsigned char hiA = (unsigned char)(typeA >> 30);
    if ((hiA & 1) == 0) {
      break;
    }
    unsigned char hiB = (unsigned char)(typeB >> 30);
    if ((hiB & 1) == 0) {
      break;
    }
    if (((typeA & 0xffff) != 0) || ((typeB & 0xffff) != 0)) {
      Gff4::TemplateView a;
      Gff4::TemplateView b;
      ((File *)fileA)->GetTemplateView(&a, typeA & 0xffff);
      ((File *)fileB)->GetTemplateView(&b, typeB & 0xffff);
      int la = a.GetLabel();
      int lb = b.GetLabel();
      if (la == -1) {
        break;
      }
      if (lb == -1) {
        break;
      }
      if (la != lb) {
        break;
      }
    }
    result = true;
  } while (0);
  return result;
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x004DA870
bool __stdcall TranslateStructType(void *srcFile, unsigned int typeWord,
                                   void *dstFile, unsigned int *out) {
  bool ok = true;
  if ((typeWord & 0xffff) == 0) {
    *out = typeWord;
  } else {
    TemplateView buf;
    ((File *)srcFile)->GetTemplateView(&buf, typeWord & 0xffff);
    unsigned int label = (unsigned int)buf.GetLabel();
    unsigned int r =
        (unsigned int)((File *)dstFile)->FindTemplateByLabel(label);
    if (r != 0xffffffff) {
      *out = (r & 0xffff) | typeWord;
    } else {
      ok = false;
    }
  }
  return ok;
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x004EBCA0
void *ReadStringAt(void *out, void *base, unsigned int offset) {
  volatile int z = 0;
  ECBase::ECString *o = (ECBase::ECString *)out;
  const wchar_t *s;
  if (offset != 0xffffffff) {
    s = (wchar_t *)((char *)base + offset + 4);
  } else {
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

namespace Gff4 {
unsigned int ReadDwordAt(void *base, unsigned int offset);
}

// FUNCTION: 0x004EBCF0
unsigned int Gff4::ReadDwordAt(void *base, unsigned int offset) {
  return *(unsigned int *)((char *)base + offset);
}

// From src/Resources/0x004EBD00_Gff4_ReadWString.cpp
// FUNCTION: 0x004EBD00
namespace Gff4 {
void *__cdecl ReadWString(void *out, void *base, int fieldOffset) {
  volatile int zero = 0;
  ReadStringAt(out, base, *(unsigned int *)((char *)base + fieldOffset));
  return out;
}
} // namespace Gff4

// From src/Resources/0x004EBD30_Gff4_ReadFloat.cpp
// Candidate for 0x004EBD30 Gff4::ReadFloat. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4 {
float ReadFloat(void *base, int fieldOffset);
}

// FUNCTION: 0x004EBD30
namespace Gff4 {
float ReadFloat(void *base, int fieldOffset) {
  return *(float *)((char *)base + fieldOffset);
}
} // namespace Gff4

// From src/Resources/0x004EBD40_Gff4_ReadByte.cpp
// Candidate for 0x004EBD40 Gff4::ReadByte. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4 {
unsigned char ReadByte(void *base, int fieldOffset);
}

// FUNCTION: 0x004EBD40
unsigned char Gff4::ReadByte(void *base, int fieldOffset) {
  return *(unsigned char *)((char *)base + fieldOffset);
}

// From src/Resources/0x00587F00_Gff4_CopyFloatVector3.cpp
namespace Gff4 {
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset);
}

// FUNCTION: 0x00587F00
namespace Gff4 {
float *CopyFloatVector3(float *__restrict dst, const void *base, int offset) {
  const char *b = (const char *)base;
  dst[0] = *(const float *)(b + offset);
  dst[1] = *(const float *)(b + offset + 4);
  dst[2] = *(const float *)(b + offset + 8);
  return dst;
}
} // namespace Gff4

// From src/Resources/0x00589CB0_Gff4_CopyFloatVector4At.cpp
namespace Gff4 {
// FUNCTION: 0x00589CB0
Math::PointUA4f CopyFloatVector4At(void *data, int offset) {
  const char *base = static_cast<const char *>(data);
  return Math::PointUA4f(*reinterpret_cast<const float *>(base + offset),
                         *reinterpret_cast<const float *>(base + offset + 4),
                         *reinterpret_cast<const float *>(base + offset + 8),
                         *reinterpret_cast<const float *>(base + offset + 12));
}
} // namespace Gff4

// From src/Resources/0x00589CE0_Gff4_ReadFloatVector4At.cpp
namespace Gff4 {
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

// FUNCTION: 0x00589CE0
void *__cdecl ReadFloatVector4At(void *out, void *data, int offset) {
  CopyFloatVector4At(out, data, offset);
  return out;
}
} // namespace Gff4

// From src/Resources/0x0058C600_Gff4_ReadUInt16At.cpp
// Candidate for 0x0058C600 Gff4::ReadUInt16At. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4 {
unsigned short ReadUInt16At(unsigned char *base, int offset);
}

// FUNCTION: 0x0058C600
namespace Gff4 {
unsigned short ReadUInt16At(unsigned char *base, int offset) {
  return *(unsigned short *)(base + offset);
}
} // namespace Gff4

// From src/Resources/0x0058C660_Gff4_ReadMatrix4At.cpp
namespace GraphicsStructures {
void *__cdecl ReadMatrix4x4(void *out, unsigned char *base, int offset);
}

namespace Gff4 {
// FUNCTION: 0x0058C660
void *__cdecl ReadMatrix4At(void *out, unsigned char *base, int offset) {
  GraphicsStructures::ReadMatrix4x4(out, base, offset);
  return out;
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x0058C680
void *CopyVector4At(void *out, unsigned char *base, int offset) {
  unsigned int *dst = static_cast<unsigned int *>(out);
  const unsigned int *src =
      reinterpret_cast<const unsigned int *>(base + offset);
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
namespace Gff4 {

// FUNCTION: 0x0058CA80
void *__cdecl ReadVector4At(void *out, unsigned char *base, int offset) {
  CopyVector4At(out, base, offset);
  return out;
}
} // namespace Gff4

namespace Gff4 {
// FUNCTION: 0x005FE6A0
void *CopyVector3(void *out, void *file, unsigned int offset) {
  float *src =
      (float *)(static_cast<char *>(static_cast<Block *>(file)->data) + offset);
  float *dst = (float *)out;
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  return out;
}
} // namespace Gff4

// From src/Resources/0x006454D0_Gff4_HasPcV40Header.cpp
namespace Gff4 {
bool __stdcall HasPcV40Header(const void *data, unsigned int size);
}
// FUNCTION: 0x00602EF0
unsigned int __cdecl Gff4::DefineModuleStruct(RootedFile *file) {
  Template t(0x55444f4d);
  reinterpret_cast<void(__cdecl *)(Gff4::Template *, Gff4::RootedFile *)>(
      &CGameObject::DefineObjectIdField)(&t, file);
  AddFieldInline(t, 0x3e8e, 14);
  AddFieldInline(t, 0x42cc, 14);
  AddFieldInline(t, 0x42cd, 14);
  AddFieldInline(t, 0x42ce, 10);
  AddFieldInline(t, 0x42cf, 10);
  AddFieldInline(t, 0x4073, 5);
  ScriptVariableTable::DefineSaveStruct(&t, file);
  GroupHostility::Save(&t, file);
  AddFieldInline(t, 0x4078, Journal::DefineSaveStruct(file) | 0x40000000);
  AddFieldInline(t, 0x418c, DefineWorldMapStruct(file) | 0x40000000);
  AddFieldInline(t, 0x41c8, ArmyControl::SaveSchema(file) | 0x40000000);
  CAmbientDialogManager::DefineSaveStruct(&t, file);
  return file->AddTemplate(&t);
}

// FUNCTION: 0x006454D0
bool __stdcall Gff4::HasPcV40Header(const void *data, unsigned int size) {
  const unsigned int *p = (const unsigned int *)data;
  bool valid = p && size > 28 && p[0] == 0x20464647 && p[1] == 0x302e3456;
  if (!valid)
    return valid;
  bool r = p[2] == 0x20204350;
  return r;
}

// From src/Resources/0x00A2A430_Gff4_SwapPrimitiveArray.cpp
void __cdecl FUN_004E9AD0(short *data, int count);
void __cdecl FUN_004E9A90(int *data, int count);
void __cdecl FUN_004E9A50(long long *data, int count);
void __cdecl FUN_004E9A90(float *data, int count);
void __cdecl FUN_004E9A50(double *data, int count);

namespace Gff4 {
void __cdecl SwapMatrix4x4fArray(void *data, int count);

// FUNCTION: 0x0069E170
unsigned int __cdecl Gff4::DefinePlayerStruct(void *builder) {
  Template t(0x52594c50);
  AddFieldInline(t, 0x3f50, SaveSchema::MakeCRP1Template(builder) | 0x60000000);
  AddFieldInline(t, 0x3fa7, 8);
  AddFieldInline(t, 0x3fa8, 0);
  AddFieldInline(t, 0x3faa, 5);
  return ((RootedFile *)builder)->AddTemplate(&t);
}

// FUNCTION: 0x00701C10
unsigned int __cdecl Gff4::DefineWorldMapStruct(RootedFile *schemaBuilder) {
  unsigned int w = MapObject::SaveTemplate(schemaBuilder);
  Template t(0x444c5257);
  AddFieldInline(t, 0x418d, 0xe);
  AddFieldInline(t, 0x418e, 0xe);
  AddFieldInline(t, 0x418f, w | 0xc0000000);
  AddFieldInline(t, 0x4196, 4);
  AddFieldInline(t, 0x4197, 4);
  return schemaBuilder->AddTemplate(&t);
}

// FUNCTION: 0x007C7420
unsigned int __cdecl Gff4::DefineMapTravelPointStruct(void *builder) {
  Gff4::Template local(0x5250414d);
  AddFieldInline(local, 0x419a, 8);
  AddFieldInline(local, 0x419b, 8);
  return ((Gff4::RootedFile *)builder)->AddTemplate(&local);
}

// FUNCTION: 0x007F81A0
unsigned int __cdecl Gff4::DefineMapLocationStruct(RootedFile *schemaBuilder) {
  Template t(0x4c50414d);
  reinterpret_cast<void(__cdecl *)(void *, void *)>(
      &CGameObject::DefineObjectIdField)(&t, schemaBuilder);
  AddFieldInline(t, 0x419e, 0x11);
  AddFieldInline(t, 0x4193, 0xe);
  AddFieldInline(t, 0x4194, 1);
  AddFieldInline(t, 0x4199, 1);
  AddFieldInline(t, 0x4195, 1);
  AddFieldInline(t, 0x4198, 1);
  return schemaBuilder->AddTemplate(&t);
}

// FUNCTION: 0x00A2A430
void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count) {
  switch (type) {
  case 2:
    Endian::SwapUInt16Array(data, count);
    return;
  case 3:
    FUN_004E9AD0(static_cast<short *>(data), count);
    return;
  case 4:
    Endian::SwapUInt32Array(data, count);
    return;
  case 5:
    FUN_004E9A90(static_cast<int *>(data), count);
    return;
  case 6:
    Endian::SwapUInt64Array(data, count);
    return;
  case 7:
    FUN_004E9A50(static_cast<long long *>(data), count);
    return;
  case 8:
    FUN_004E9A90(static_cast<float *>(data), count);
    return;
  case 9:
    FUN_004E9A50(static_cast<double *>(data), count);
    return;
  case 10:
    Endian::SwapVector3Array(data, count);
    return;
  case 0xc:
    Endian::SwapVector4Array(data, count);
    return;
  case 0xd:
    Endian::SwapVector4Array(data, count);
    return;
  case 0xf:
    Endian::SwapColorArray(data, count);
    return;
  case 0x10:
    SwapMatrix4x4fArray(data, count);
    return;
  case 0xe:
    Endian::SwapUInt32Array(data, count);
    return;
  case 0x11:
    Endian::SwapUInt32Array(data, count * 2);
    return;
  }
  return;
}
} // namespace Gff4
