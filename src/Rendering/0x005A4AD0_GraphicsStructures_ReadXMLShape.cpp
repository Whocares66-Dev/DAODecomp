// XML_Document_Node.h supplies its own ABI declarations for string values.
#include "ECBase/ECString.h"
#include "XML_Document_Node.h"
#include "Gff4/TypeWord.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/TemplateView.h"
namespace Gff4 {
struct TemporaryView : TemplateView {
  TemporaryView() {}
};
} // namespace Gff4
#include "Gff4/TemplateView.h"
extern ECBase::ECString g_emptyString;
class String : public ECBase::ECString {
public:
  String(const wchar_t *s) : ECBase::ECString(s) {}
  operator const ECBase::ECString &() const {
    return reinterpret_cast<const ECBase::ECString &>(*this);
  }
  int WideToLong();
};
class GraphicsStructures {
public:
  char pad0[0xbc];
  float unkBC;
  char padC0[0x23c];
  unsigned unk2FC, unk300, unk304, unk308, unk30C;
  int ParseShapeType(void *);
  int ParseCollisionGroup(void *);
  void ParseVector4Text(ECBase::ECString *, float *);
  void ReadXMLShapeBox(void *, void *);
  void ReadXMLShapeCapsule(void *, void *);
  void ReadXMLShapeSphere(void *, void *);
  void ReadPHYMeshShape(void *, void *);
  void StorePHYMeshShapeCookedData(void *, Gff4::FlatRef *);
  void ReadXMLShape(XML_Document_Node *, Gff4::FlatRef *);
};
// FUNCTION: 0x005A4AD0
void GraphicsStructures::ReadXMLShape(XML_Document_Node *node,
                                      Gff4::FlatRef *ref) {
  Gff4::FlatFile *file = ref->file;
  unsigned type =
      ParseShapeType(&node->GetAttribute(String(L"Type"), g_emptyString));
  struct {
    __m128 rotation, position;
  } vectors;
  __m128 &rotation = vectors.rotation;
  __m128 &position = vectors.position;
  rotation.m128_f32[0] = 0.0;
  rotation.m128_f32[1] = 0.0;
  rotation.m128_f32[2] = 0.0;
  rotation.m128_f32[3] = 1.0;
  position.m128_f32[0] = 0.0;
  position.m128_f32[1] = 0.0;
  position.m128_f32[2] = 0.0;
  position.m128_f32[3] = 1.0;
  ParseVector4Text((ECBase::ECString *)&node->GetAttribute(String(L"Rotation"),
                                                           g_emptyString),
                   (float *)&rotation);
  ParseVector4Text((ECBase::ECString *)&node->GetAttribute(String(L"Position"),
                                                           g_emptyString),
                   (float *)&position);
  unsigned group = ParseCollisionGroup(
      &node->GetAttribute(String(L"CollisionGroup"), g_emptyString));
  ECBase::ECString allow;
  allow = node->GetAttribute(String(L"AllowEmitterSpawn"), g_emptyString);
  int enabled =
      allow.length() == 0 ? 1 : ((ECBase::ECString *)&allow)->WideToLong();
  unsigned value = type;
  ref->SetDwordField(static_cast<Gff4::TemplateView *>(
                         ref->GetTemplateView(&Gff4::TemporaryView()))
                         ->FindFieldById(0x17aa),
                     &value);
  ref->SetStringField(0x1861,
                      &node->GetAttribute(String(L"Name"), g_emptyString));
  ref->SetStringField(0x17ab,
                      &node->GetAttribute(String(L"PMatName"), g_emptyString));
  ref->SetFloat4Field(static_cast<Gff4::TemplateView *>(
                          ref->GetTemplateView(&Gff4::TemporaryView()))
                          ->FindFieldById(0x17ac),
                      (float *)&rotation);
  ref->SetVector4Field(static_cast<Gff4::TemplateView *>(
                           ref->GetTemplateView(&Gff4::TemporaryView()))
                           ->FindFieldById(0x17ad),
                       (float *)&position);
  {
    unsigned groupValue = group;
    ref->SetDwordField(static_cast<Gff4::TemplateView *>(
                           ref->GetTemplateView(&Gff4::TemporaryView()))
                           ->FindFieldById(0x1865),
                       &groupValue);
  }
  unsigned char b;
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17af),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_ALL", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b0),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_NONE", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b1),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_ITEMS", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b2),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_CREATURES", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b3),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_PLACEABLES", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b4),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_TRIGGERS", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(static_cast<Gff4::TemplateView *>(
                          ref->GetTemplateView(&Gff4::TemporaryView()))
                          ->FindFieldById(0x17b5),
                      &(b = reinterpret_cast<ECBase::ECString &>(
                                node->GetAttribute(L"GROUP_MASK_STATICGEOMETRY",
                                                   g_emptyString))
                                .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x1822),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_EFFECTS", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x1823),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_WAYPOINTS", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x17b6),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_NONWALKABLE", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x18a1),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_WALKABLE", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x1885),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_WATER", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  {
    ref->SetByteField(
        static_cast<Gff4::TemplateView *>(
            ref->GetTemplateView(&Gff4::TemporaryView()))
            ->FindFieldById(0x1897),
        &(b = reinterpret_cast<ECBase::ECString &>(
                  node->GetAttribute(L"GROUP_MASK_TERRAIN_WALL", g_emptyString))
                  .EqualsNoCase(L"true")));
  }
  b = enabled != 0;
  ref->SetByteField(static_cast<Gff4::TemplateView *>(
                        ref->GetTemplateView(&Gff4::TemporaryView()))
                        ->FindFieldById(0x1864),
                    &b);
  {
    ref->SetByteField(static_cast<Gff4::TemplateView *>(
                          ref->GetTemplateView(&Gff4::TemporaryView()))
                          ->FindFieldById(0x186c),
                      &(b = reinterpret_cast<ECBase::ECString &>(
                                node->GetAttribute(L"Fadeable", g_emptyString))
                                .EqualsNoCase(L"true")));
  }
  float *volume = &unkBC;
  *volume = 0.0;
  switch (type) {
  case 2: {
    Gff4::FlatRef shape;
    file->GetRefAtOffset(&shape, file->AllocStruct(unk2FC, 0));
    ref->SetStructRefFieldById(0x1b56, &shape);
    ReadXMLShapeBox(node, &shape);
    break;
  }
  case 3: {
    Gff4::FlatRef shape;
    file->GetRefAtOffset(&shape, file->AllocStruct(unk300, 0));
    ref->SetStructRefFieldById(0x1b56, &shape);
    ReadXMLShapeCapsule(node, &shape);
    break;
  }
  case 1: {
    Gff4::FlatRef shape;
    file->GetRefAtOffset(&shape, file->AllocStruct(unk304, 0));
    ref->SetStructRefFieldById(0x1b56, &shape);
    ReadXMLShapeSphere(node, &shape);
    break;
  }
  case 5: {
    Gff4::FlatRef shape;
    file->GetRefAtOffset(&shape, file->AllocStruct(unk308, 0));
    ref->SetStructRefFieldById(0x1b56, &shape);
    ReadPHYMeshShape(node, &shape);
    break;
  }
  case 4: {
    Gff4::FlatRef shape;
    file->GetRefAtOffset(&shape, file->AllocStruct(unk30C, 0));
    ref->SetStructRefFieldById(0x1b56, &shape);
    StorePHYMeshShapeCookedData(node, &shape);
    break;
  }
  }
  ref->SetFloatField(static_cast<Gff4::TemplateView *>(
                         ref->GetTemplateView(&Gff4::TemporaryView()))
                         ->FindFieldById(0x1860),
                     volume);
}
