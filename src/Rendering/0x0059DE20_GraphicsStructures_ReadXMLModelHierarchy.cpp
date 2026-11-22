
namespace std {
template<class T> class vector {
public:
 int allocator; T* first; T* last; T* end;
 vector(unsigned); ~vector(); void push_back(const T&); T* data();
 unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
};
}
namespace std {
class wstring {
public:
 int allocator; wchar_t buffer[8]; unsigned length; unsigned capacity;
 wstring(); wstring(const wchar_t*); wstring(const char*); wstring(const wstring&); ~wstring();
 void* FUN_004C4BE0(void*);
};
}
class String : public std::wstring {
public:
 __forceinline String(const wchar_t* s) : std::wstring(s) {}
 __forceinline String(const char* s) : std::wstring(s) {}
 __forceinline String(const String& s) : std::wstring(s) {}
 int WideToLong(); float WideToFloat();
};
namespace ECBase { class ECString : public String {
public:
 __forceinline ECString(const wchar_t* s) : String(s) {}
 __forceinline ECString(const char* s) : String(s) {}
}; }
class XML_Document_Node { public: ECBase::ECString& GetAttribute(const ECBase::ECString&, ECBase::ECString&); };
#include "Gff4/TemplateView.h"
namespace Gff4 {
class FlatFile;
class FlatRef {
public:
 FlatFile* file; unsigned offset, field8;
 TemplateView GetTemplateView();
 void SetStringField(unsigned, void*);
 void SetOffsetField(void*, unsigned);
 void SetDwordField(void*, const unsigned*);
 void SetFloatField(void*, const float*);
 void SetByteField(void*, const unsigned char*);
 void SetVector4Field(void*, const float*);
};
}
#include <xmmintrin.h>
namespace std {
class ios_base { public: int pad[0x88/4]; ~ios_base(); };
template<class C, class T, class A> class basic_stringstream : public ios_base {
public:
 basic_stringstream();
 void* ResetWideStringStream(wstring);
};
template<class T> struct char_traits;
template<class T> class allocator;
}

unsigned char __fastcall FUN_004D29D0(void*);
namespace ECBase { template<class T> class ECDynArray { public: T* data(); }; }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class _Tree {
public:
 struct _Node { _Node* left; _Node* parent; _Node* right; wstring key; T second; };
 class const_iterator {
 public:
  const_iterator() : owner(0), ptr(0) {}
  const_iterator(const _Tree* c, _Node* p) : owner(c), ptr(p) {}
  __declspec(noalias) void _Inc();
  __forceinline _Node* operator->() const {
   const _Tree* c=owner; _Node* p=ptr;
   if (!c) _invalid_parameter_noinfo();
   if (p == c->head) _invalid_parameter_noinfo();
   return p;
  }
  __forceinline bool operator==(const const_iterator& r) const {
   const _Tree* c=owner; _Node* end=r.ptr;
   if (!c || c!=r.owner) _invalid_parameter_noinfo();
   return ptr==end;
  }
  const _Tree* owner; _Node* ptr;
 };
 _Node*& leftmost() const { return head->left; }
 const_iterator begin() const { return const_iterator(this,leftmost()); }
 const_iterator end() const { return const_iterator(this,head); }
 int unk0; _Node* head; unsigned count;
};
}
namespace Core {
template<class K,class V> class Map {
public:
 struct Iterator { typename std::_Tree<V>::const_iterator it; bool valid; };
 void Begin(Iterator& i) const { if (entries.count) { i.it=entries.begin(); i.valid=true; } else i.valid=false; }
 const V& Value(const Iterator& i) const { return i.valid ? i.it->second : defaultValue; }
 void Next(Iterator& i) const { if(i.valid) { i.it._Inc(); if(i.it==entries.end()) i.valid=false; } }
 std::_Tree<V> entries; K defaultKey; V defaultValue;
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
extern ECBase::ECString g_emptyString;
__forceinline int ToLong(ECBase::ECString& s) { return ((String*)&s)->WideToLong(); }
__forceinline float ToFloat(ECBase::ECString& s) { return ((String*)&s)->WideToFloat(); }

__forceinline void SetFloat(Gff4::FlatRef* out, unsigned id, const float& value) {
 out->SetFloatField(out->GetTemplateView().FindFieldById(id), &value);
}
__forceinline void SetByte(Gff4::FlatRef* out, unsigned id, const unsigned char& value) {
 out->SetByteField(out->GetTemplateView().FindFieldById(id), &value);
}

__forceinline void SetDword(Gff4::FlatRef* out, unsigned id, const unsigned& value) {
 out->SetDwordField(out->GetTemplateView().FindFieldById(id), &value);
}
__forceinline void SetOffset(Gff4::FlatRef* out, unsigned id, unsigned value) {
 out->SetOffsetField(out->GetTemplateView().FindFieldById(id), value);
}
namespace Math {
struct Vector3f { float x,y,z; int unkC; Vector3f() : x(0.0),y(0.0),z(0.0) {} };
struct __declspec(align(16)) Vector4f {
 float x,y,z,w;
 Vector4f(float a,float b,float c,float d):x(a),y(b),z(c),w(d) {}
};
}
__forceinline void SetVector(Gff4::FlatRef* out, unsigned id, const Math::Vector4f& value) {
 out->SetVector4Field(out->GetTemplateView().FindFieldById(id), &value.x);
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
 out->SetStringField(6000, &node->GetAttribute(ECBase::ECString(L"Name"), g_emptyString));
 if (flag) {
  out->SetStringField(0x1775, &node->GetAttribute(ECBase::ECString(L"ModelDataName"), g_emptyString));
  std::vector<std::wstring> meshes(0);
  std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > stream;
  std::wstring word;
  stream.ResetWideStringStream(node->GetAttribute(ECBase::ECString(L"ReferencedMeshes"), g_emptyString));
  while (FUN_004D29D0(&stream) != 1) { word.FUN_004C4BE0(&stream); meshes.push_back(word); }
  unsigned count = meshes.size();
  GraphicsStructures* file = (GraphicsStructures*)out->file;
  unsigned list = file->CreateStringList(count, meshes.data());
  SetOffset(out, 0x18a2, list);
  out->SetStringField(0x1868, &node->GetAttribute(ECBase::ECString(L"FXActorName"), g_emptyString));
  SetDword(out, 0x1870, unkD0);
  if (ToLong(node->GetAttribute(ECBase::ECString("UseRemoteMaterial"), ECBase::ECString(L"0"))) != 0) {
   Math::Vector3f xyz;
   ParseVector3Text(node->GetAttribute(ECBase::ECString(L"RemoteMaterialTintColor"), ECBase::ECString(L"1 1 1 1")), &xyz.x);
   SetVector(out, 0x18bc, Math::Vector4f(xyz.x, xyz.y, xyz.z, 1.0f));
   out->SetStringField(0x18b7, &node->GetAttribute(ECBase::ECString(L"RemoteMaterialDecalName"), g_emptyString));
   SetFloat(out, 0x18b8, ToFloat(node->GetAttribute(ECBase::ECString(L"RemoteMaterialFresnelFalloff"), ECBase::ECString(L"0"))));
   SetByte(out, 0x18b9, ToLong(node->GetAttribute(ECBase::ECString(L"RemoteMaterialInvertFresnel"), ECBase::ECString(L"0"))) != 0);
   SetFloat(out, 0x18bb, ToFloat(node->GetAttribute(ECBase::ECString(L"RemoteMaterialAlpha"), ECBase::ECString(L"1"))));
  }
  std::wstring presim(node->GetAttribute(ECBase::ECString(L"PreSimulateTime"), g_emptyString));
  if (presim.length) {
   SetFloat(out, 0x18bd, ((String*)&presim)->WideToFloat());
  }
  PopulateNodeIndices(out);
 }
}

