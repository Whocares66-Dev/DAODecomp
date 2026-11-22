// XML_Document_Node.h supplies its own ABI declarations for string values.
#define wstring wstring_real
#include "ECBase/ECString.h"
#undef wstring
#define ECString XMLAttributeString
#include "XML_Document_Node.h"
#undef ECString
#include "Gff4/TypeWord.h"
#define TypeWord FlatRefTypeWord
#define File FlatRefFileBase
#define FlatFile FlatRefFlatFileBase
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"
#undef TemplateView
#undef TypeWord
#undef File
#undef FlatFile
#include "Gff4/TemplateView.h"
namespace Gff4 {
struct TemporaryView : TemplateView { TemporaryView() {} };
struct File : FlatRefFileBase {
 unsigned AllocStruct(unsigned, const void*);
};
struct FlatFile : FlatRefFlatFileBase {
 FlatRef GetRefAtOffset(unsigned);
};
}
#include "Gff4/TemplateView.h"
extern ECBase::XMLAttributeString g_emptyString;
class String : public std::wstring { public: String(const wchar_t* s):std::wstring(s) {} operator const ECBase::XMLAttributeString&() const { return reinterpret_cast<const ECBase::XMLAttributeString&>(*this); } int WideToLong(); };
class GraphicsStructures {
public:
 char pad0[0xbc]; float unkBC; char padC0[0x23c]; unsigned unk2FC, unk300, unk304, unk308, unk30C;
 int ParseShapeType(void*); int ParseCollisionGroup(void*);
 void ParseVector4Text(std::wstring*, float*);
 void ReadXMLShapeBox(void*,void*); void ReadXMLShapeCapsule(void*,void*); void ReadXMLShapeSphere(void*,void*); void ReadPHYMeshShape(void*,void*); void StorePHYMeshShapeCookedData(void*,Gff4::FlatRef*);
 void ReadXMLShape(XML_Document_Node*, Gff4::FlatRef*);
};
// FUNCTION: 0x005A4AD0
void GraphicsStructures::ReadXMLShape(XML_Document_Node* node, Gff4::FlatRef* ref) {
 Gff4::FlatFile* file = static_cast<Gff4::FlatFile*>(ref->file);
 unsigned type = ParseShapeType(&node->GetAttribute(String(L"Type"),g_emptyString));
 struct { __m128 rotation, position; } vectors; __m128& rotation = vectors.rotation; __m128& position = vectors.position; rotation.m128_f32[0]=0.0; rotation.m128_f32[1]=0.0; rotation.m128_f32[2]=0.0; rotation.m128_f32[3]=1.0;
  position.m128_f32[0]=0.0; position.m128_f32[1]=0.0; position.m128_f32[2]=0.0; position.m128_f32[3]=1.0;
 ParseVector4Text((std::wstring*)&node->GetAttribute(String(L"Rotation"),g_emptyString),(float*)&rotation);
 ParseVector4Text((std::wstring*)&node->GetAttribute(String(L"Position"),g_emptyString),(float*)&position);
 unsigned group = ParseCollisionGroup(&node->GetAttribute(String(L"CollisionGroup"),g_emptyString));
 struct AllowText {
  wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
  __forceinline std::wstring& text() { return *reinterpret_cast<std::wstring*>(storage); }
  __forceinline AllowText() { text().std::wstring::wstring(); }
  __forceinline ~AllowText() { text().std::wstring::~wstring(); }
 } allowStorage;
 std::wstring& allow = allowStorage.text();
 allow = (std::wstring&)node->GetAttribute(String(L"AllowEmitterSpawn"),g_emptyString);
 int enabled = allow.length == 0 ? 1 : ((String*)&allow)->WideToLong();
 unsigned value = type;
 ref->SetDwordField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17aa),&value);
 ref->SetStringField(0x1861,&node->GetAttribute(String(L"Name"),g_emptyString));
 ref->SetStringField(0x17ab,&node->GetAttribute(String(L"PMatName"),g_emptyString));
 ref->SetFloat4Field(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17ac),(float*)&rotation);
 ref->SetVector4Field(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17ad),(float*)&position);
 { unsigned groupValue = group; ref->SetDwordField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1865),&groupValue); }
 unsigned char b;
 { String key(L"GROUP_MASK_ALL"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17af),&b); }
 { String key(L"GROUP_MASK_NONE"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b0),&b); }
 { String key(L"GROUP_MASK_ITEMS"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b1),&b); }
 { String key(L"GROUP_MASK_CREATURES"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b2),&b); }
 { String key(L"GROUP_MASK_PLACEABLES"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b3),&b); }
 { String key(L"GROUP_MASK_TRIGGERS"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b4),&b); }
 { String key(L"GROUP_MASK_STATICGEOMETRY"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b5),&b); }
 { String key(L"GROUP_MASK_EFFECTS"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1822),&b); }
 { String key(L"GROUP_MASK_WAYPOINTS"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1823),&b); }
 { String key(L"GROUP_MASK_NONWALKABLE"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x17b6),&b); }
 { String key(L"GROUP_MASK_WALKABLE"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x18a1),&b); }
 { String key(L"GROUP_MASK_WATER"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1885),&b); }
 { String key(L"GROUP_MASK_TERRAIN_WALL"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1897),&b); }
 b = enabled != 0;
 ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1864),&b);
 { String key(L"Fadeable"); b = reinterpret_cast<ECBase::ECString&>(node->GetAttribute(key,g_emptyString)).EqualsNoCase(L"true"); ref->SetByteField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x186c),&b); }
 float* volume = &unkBC;
 *volume = 0.0;
 switch(type) {
 case 2: {
  Gff4::FlatRef shape = file->GetRefAtOffset(reinterpret_cast<Gff4::File*>(file)->AllocStruct(unk2FC, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeBox(node,&shape); break;
 }
 case 3: {
  Gff4::FlatRef shape = file->GetRefAtOffset(reinterpret_cast<Gff4::File*>(file)->AllocStruct(unk300, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeCapsule(node,&shape); break;
 }
 case 1: {
  Gff4::FlatRef shape = file->GetRefAtOffset(reinterpret_cast<Gff4::File*>(file)->AllocStruct(unk304, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeSphere(node,&shape); break;
 }
 case 5: {
  Gff4::FlatRef shape = file->GetRefAtOffset(reinterpret_cast<Gff4::File*>(file)->AllocStruct(unk308, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadPHYMeshShape(node,&shape); break;
 }
 case 4: {
  Gff4::FlatRef shape = file->GetRefAtOffset(reinterpret_cast<Gff4::File*>(file)->AllocStruct(unk30C, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  StorePHYMeshShapeCookedData(node,&shape); break;
 }
 }
 ref->SetFloatField(static_cast<Gff4::TemplateView*>(ref->GetTemplateView(&Gff4::TemporaryView()))->FindFieldById(0x1860),volume);
}
