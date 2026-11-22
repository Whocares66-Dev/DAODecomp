// XML owns a legacy wide-string declaration; keep ECString's native STL base distinct.
#define raw allocatorSlot; wchar_t buffer[8]; typedef int LegacyRawArray
#define pad pad; wstring(const char*)
#define ECString XMLString
#include "XML_Document_Node.h"
#undef ECString
#undef pad
#undef raw
#define wstring wstring_real
#include "ECBase/ECString.h"
#undef wstring
#define TemplateView FlatRefTemplateView
#include "Gff4/FlatRef.h"
#undef TemplateView
#include "Gff4/TemplateView.h"
#include "std/_Tree/const_iterator.h"

namespace std {
template<> class vector<wstring, allocator<wstring> > {
public:
 int allocatorSlot; wstring* first; wstring* last; wstring* end;
 vector(unsigned); ~vector(); void push_back(const wstring&); wstring* data();
 unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
};
template<> class basic_stringstream<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
 int storage[0x88/4];
 basic_stringstream(); ~basic_stringstream();
};
}
class String : public std::wstring {
public:
 __forceinline String(const wchar_t* s) : std::wstring(s) {}
 __forceinline String(const char* s) : std::wstring(s) {}
 int WideToLong(); float WideToFloat(); void* FUN_004C4BE0(void*);
};
class AttributeString : public String {
public:
 __forceinline AttributeString(const wchar_t* s) : String(s) {}
 __forceinline AttributeString(const char* s) : String(s) {}
 __forceinline operator ECBase::XMLString&() { return *(ECBase::XMLString*)this; }
};
class WideStringStream { public: void* ResetWideStringStream(std::wstring); };
unsigned char __fastcall FUN_004D29D0(void*);
__forceinline void* GetField(Gff4::FlatRef* out, unsigned id) {
 Gff4::TemplateView view;
 return ((Gff4::TemplateView*)out->GetTemplateView(&view))->FindFieldById(id);
}
namespace Core {
template<class K,class V> class Map {
public:
 struct Iterator { typename std::multimap<K,V>::const_iterator it; bool valid; };
 void Begin(Iterator& i) const { if (entries.size()) { i.it=entries.begin(); i.valid=true; } else i.valid=false; }
 const V& Value(const Iterator& i) const { return i.valid ? i.it->second : defaultValue; }
 void Next(Iterator& i) const { if(i.valid) { i.it._Inc(); if(i.it==entries.end()) i.valid=false; } }
 std::multimap<K,V> entries; K defaultKey; V defaultValue;
};
}

class GraphicsStructures {
public:
 char pad0[0xd0]; unsigned int unkD0;
 Core::Map<std::wstring, Gff4::FlatRef> nameMap;
 void ReadXMLModelHierarchy(XML_Document_Node*, Gff4::FlatRef*, bool);
 __forceinline void PopulateNodeIndices(Gff4::FlatRef* out);
 void ParseVector3Text(const std::wstring&, float*);
 int CreateStringList(unsigned, void*);
};
extern ECBase::XMLString g_emptyString;
__forceinline int ToLong(ECBase::XMLString& s) { return ((String*)&s)->WideToLong(); }
__forceinline float ToFloat(ECBase::XMLString& s) { return ((String*)&s)->WideToFloat(); }

__forceinline void SetFloat(Gff4::FlatRef* out, unsigned id, const float& value) {
 out->SetFloatField(GetField(out, id), &value);
}
__forceinline void SetByte(Gff4::FlatRef* out, unsigned id, const unsigned char& value) {
 out->SetByteField(GetField(out, id), &value);
}

__forceinline void SetDword(Gff4::FlatRef* out, unsigned id, const unsigned& value) {
 out->SetDwordField(GetField(out, id), &value);
}
__forceinline void SetOffset(Gff4::FlatRef* out, unsigned id, unsigned value) {
 out->SetOffsetField(GetField(out, id), value);
}
namespace Math {
struct Vector3f { float x,y,z; int unkC; Vector3f() : x(0.0),y(0.0),z(0.0) {} };
struct __declspec(align(16)) Vector4f {
 float x,y,z,w;
 Vector4f(float a,float b,float c,float d):x(a),y(b),z(c),w(d) {}
};
}
__forceinline void SetVector(Gff4::FlatRef* out, unsigned id, const Math::Vector4f& value) {
 out->SetVector4Field(GetField(out, id), &value.x);
}
__forceinline void GraphicsStructures::PopulateNodeIndices(Gff4::FlatRef* out) {
  unsigned index = 0;
  Core::Map<std::wstring,Gff4::FlatRef>::Iterator it;
  for(nameMap.Begin(it); it.valid; nameMap.Next(it), ++index) {
   Gff4::FlatRef* item = const_cast<Gff4::FlatRef*>(&nameMap.Value(it));
   SetDword(item, 0x1882, index);
  }
  SetDword(out, 0x1883, index);
}
// FUNCTION: 0x0059DE20
void GraphicsStructures::ReadXMLModelHierarchy(XML_Document_Node* node, Gff4::FlatRef* out, bool flag) {
 out->SetStringField(6000, &node->GetAttribute(AttributeString(L"Name"), g_emptyString));
 if (flag) {
  out->SetStringField(0x1775, &node->GetAttribute(AttributeString(L"ModelDataName"), g_emptyString));
  std::vector<std::wstring> meshes(0);
  std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > stream;
  std::wstring word;
  ((WideStringStream*)&stream)->ResetWideStringStream(node->GetAttribute(AttributeString(L"ReferencedMeshes"), g_emptyString));
  while (FUN_004D29D0(&stream) != 1) { ((String*)&word)->FUN_004C4BE0(&stream); meshes.push_back(word); }
  unsigned count = meshes.size();
  GraphicsStructures* file = (GraphicsStructures*)out->file;
  unsigned list = file->CreateStringList(count, meshes.data());
  SetOffset(out, 0x18a2, list);
  out->SetStringField(0x1868, &node->GetAttribute(AttributeString(L"FXActorName"), g_emptyString));
  SetDword(out, 0x1870, unkD0);
  if (ToLong(node->GetAttribute(AttributeString("UseRemoteMaterial"), AttributeString(L"0"))) != 0) {
   Math::Vector3f xyz;
   ParseVector3Text(node->GetAttribute(AttributeString(L"RemoteMaterialTintColor"), AttributeString(L"1 1 1 1")), &xyz.x);
   SetVector(out, 0x18bc, Math::Vector4f(xyz.x, xyz.y, xyz.z, 1.0f));
   out->SetStringField(0x18b7, &node->GetAttribute(AttributeString(L"RemoteMaterialDecalName"), g_emptyString));
   SetFloat(out, 0x18b8, ToFloat(node->GetAttribute(AttributeString(L"RemoteMaterialFresnelFalloff"), AttributeString(L"0"))));
   SetByte(out, 0x18b9, ToLong(node->GetAttribute(AttributeString(L"RemoteMaterialInvertFresnel"), AttributeString(L"0"))) != 0);
   SetFloat(out, 0x18bb, ToFloat(node->GetAttribute(AttributeString(L"RemoteMaterialAlpha"), AttributeString(L"1"))));
  }
  std::wstring presim(node->GetAttribute(AttributeString(L"PreSimulateTime"), g_emptyString));
  if (presim.length) {
   SetFloat(out, 0x18bd, ((String*)&presim)->WideToFloat());
  }
  PopulateNodeIndices(out);
 }
}


