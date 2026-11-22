// Packet headers need a 16-byte TemplateView and by-value view/ref results.
// Keep the corrected declarations here so this file builds independently.
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#define wstring wstring_real
#include <vector>
#include <utility>
#undef wstring
#include <string.h>
#include "XMLParser3000/XMLNodeBuilder.h"
namespace std {
class wstring {
public:
 wchar_t raw[8]; int rawPad; unsigned length; int pad;
 wstring(); wstring(const wchar_t*); wstring(const wchar_t*, unsigned); wstring(const wstring&); ~wstring();
 wstring& append(const wstring&); void operator=(const wstring&);
};
}
namespace ECBase {
class ECString {
 int raw[7];

public:
 ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
 ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); }
 ECString Trim(const wchar_t*);
 bool operator==(const ECString&);
 bool EqualsNoCase(const wchar_t*);
};
}
class XML_Document_Node : public XMLParser3000::XMLNodeBuilder {
public:
 XML_Document_Node();
 virtual ~XML_Document_Node();
 virtual void ReadAttributes(void*);
 virtual void StartChildElement(const wchar_t*, void*);
 virtual bool EndChildElement(void*, void*, unsigned char*);
 virtual void AppendText(void*, int);
 void AppendText(const wchar_t*, unsigned int);
 void* StartChildElement(wchar_t*, void*);
 void* GetName(void*);
 ECBase::ECString GetName();
 void* GetText(void*);
 ECBase::ECString& GetAttribute(const ECBase::ECString&, ECBase::ECString&);
 bool HasDescendant(const void*);
 void AddAttribute(const void*, const void*);
 std::wstring XML_Document_Node_data;
 std::vector<std::pair<std::wstring, std::wstring> > attributes;
 std::vector<XML_Document_Node*> children;
 std::wstring text;
};
#include <xmmintrin.h>
#include <vector>
namespace Gff4 {
struct FieldInfo { unsigned int unk0; unsigned short word4, unk6; int dword8; };

struct File { unsigned AllocStruct(unsigned, const void*); TemplateView* GetTemplateView(void*, unsigned int); };
struct Buf : std::vector<unsigned char> { unsigned int Ptr() { if (!empty()) return (unsigned int)&*begin(); return 0; } };
class FlatRef;
struct FlatFile : File { FlatRef GetRefAtOffset(unsigned); char pad0[0x2c]; Buf data; int AddString(void*); };
struct FieldRef {
 unsigned int unk0;
 union { unsigned int flags; struct { unsigned short index, unk6; }; };
 unsigned int offset;
 bool IsStructRef() const { return ((flags >> 29) & 1) != 0; }
 static bool Bit30(unsigned int w) { return ((w >> 30) & 1) != 0; }
};

class FlatRef {
public:
 FlatFile* file;
 union { int offset; unsigned int index; };
 union { unsigned int field8; unsigned char* field8ptr; };
 void* GetFieldPtr(void*);
 void SetVector4Field(void*, const float*);
 void SetVector4Field(FieldRef*, const float*);
 void SetDwordField(void*, const unsigned int*);
 void SetFloatField(void*, const float*);
 TemplateView GetTemplateView();
 TemplateView* GetTemplateView(void*, unsigned int, void*);
 void SetOffsetField(void*, unsigned int);
 void SetOffsetFieldById(int, unsigned int);
 void* Set(FlatFile*, unsigned int, unsigned int);
 void* GetStructListElement(void*, unsigned int);
 void SetVector4FieldById(unsigned int, const float*);
 void SetStringElement(unsigned int, void*);
 void SetStringField(unsigned int, void*);
 void SetByteField(void*, const unsigned char*);
 void* GetFieldRefById(void*, unsigned int);
 void* GetFieldRefById(FieldRef*, unsigned int);
 void SetStructRefField(void*);
 void SetStructRefFieldById(unsigned int, void*);
 void SetDword4Field(void*, const unsigned int*);
 void SetFloat16Field(unsigned int, float*);
 void SetFloat4Field(void*, const float*);
 void* GetFieldRef(void*, void*);
 void* GetDataPtr();
 void SetGenericRef(void*, unsigned int, unsigned int);
 void SetGenericRef(void*, TypeWord, unsigned int);
 void SetStructRefField(FieldRef*, FlatRef*);
};
}
extern ECBase::ECString g_emptyString;
class String: public ECBase::ECString { public: String(const wchar_t* s):ECBase::ECString(s) {} int WideToLong(); };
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
 Gff4::FlatFile* file = ref->file;
 unsigned type = ParseShapeType(&node->GetAttribute(String(L"Type"),g_emptyString));
 struct { __m128 rotation, position; } vectors; __m128& rotation = vectors.rotation; __m128& position = vectors.position; rotation.m128_f32[0]=0.0; rotation.m128_f32[1]=0.0; rotation.m128_f32[2]=0.0; rotation.m128_f32[3]=1.0;
  position.m128_f32[0]=0.0; position.m128_f32[1]=0.0; position.m128_f32[2]=0.0; position.m128_f32[3]=1.0;
 ParseVector4Text((std::wstring*)&node->GetAttribute(String(L"Rotation"),g_emptyString),(float*)&rotation);
 ParseVector4Text((std::wstring*)&node->GetAttribute(String(L"Position"),g_emptyString),(float*)&position);
 unsigned group = ParseCollisionGroup(&node->GetAttribute(String(L"CollisionGroup"),g_emptyString));
 std::wstring allow;
 allow = (std::wstring&)node->GetAttribute(String(L"AllowEmitterSpawn"),g_emptyString);
 int enabled = allow.length == 0 ? 1 : ((String*)&allow)->WideToLong();
 unsigned value = type;
 ref->SetDwordField(ref->GetTemplateView().FindFieldById(0x17aa),&value);
 ref->SetStringField(0x1861,&node->GetAttribute(String(L"Name"),g_emptyString));
 ref->SetStringField(0x17ab,&node->GetAttribute(String(L"PMatName"),g_emptyString));
 ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(0x17ac),(float*)&rotation);
 ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x17ad),(float*)&position);
 { unsigned groupValue = group; ref->SetDwordField(ref->GetTemplateView().FindFieldById(0x1865),&groupValue); }
 unsigned char b;
 { String key(L"GROUP_MASK_ALL"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17af),&b); }
 { String key(L"GROUP_MASK_NONE"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b0),&b); }
 { String key(L"GROUP_MASK_ITEMS"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b1),&b); }
 { String key(L"GROUP_MASK_CREATURES"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b2),&b); }
 { String key(L"GROUP_MASK_PLACEABLES"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b3),&b); }
 { String key(L"GROUP_MASK_TRIGGERS"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b4),&b); }
 { String key(L"GROUP_MASK_STATICGEOMETRY"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b5),&b); }
 { String key(L"GROUP_MASK_EFFECTS"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x1822),&b); }
 { String key(L"GROUP_MASK_WAYPOINTS"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x1823),&b); }
 { String key(L"GROUP_MASK_NONWALKABLE"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17b6),&b); }
 { String key(L"GROUP_MASK_WALKABLE"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x18a1),&b); }
 { String key(L"GROUP_MASK_WATER"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x1885),&b); }
 { String key(L"GROUP_MASK_TERRAIN_WALL"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x1897),&b); }
 b = enabled != 0;
 ref->SetByteField(ref->GetTemplateView().FindFieldById(0x1864),&b);
 { String key(L"Fadeable"); b = node->GetAttribute((ECBase::ECString&)key,g_emptyString).EqualsNoCase(L"true"); ref->SetByteField(ref->GetTemplateView().FindFieldById(0x186c),&b); }
 float* volume = &unkBC;
 *volume = 0.0;
 switch(type) {
 case 2: {
  Gff4::FlatRef shape = file->GetRefAtOffset(file->AllocStruct(unk2FC, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeBox(node,&shape); break;
 }
 case 3: {
  Gff4::FlatRef shape = file->GetRefAtOffset(file->AllocStruct(unk300, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeCapsule(node,&shape); break;
 }
 case 1: {
  Gff4::FlatRef shape = file->GetRefAtOffset(file->AllocStruct(unk304, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadXMLShapeSphere(node,&shape); break;
 }
 case 5: {
  Gff4::FlatRef shape = file->GetRefAtOffset(file->AllocStruct(unk308, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  ReadPHYMeshShape(node,&shape); break;
 }
 case 4: {
  Gff4::FlatRef shape = file->GetRefAtOffset(file->AllocStruct(unk30C, 0));
  ref->SetStructRefFieldById(0x1b56, &shape);
  StorePHYMeshShapeCookedData(node,&shape); break;
 }
 }
 ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x1860),volume);
}
