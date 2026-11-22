#include <stdlib.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { class wstring { public: int pad; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned length, capacity; wstring(const wchar_t*); wstring(const char*); wstring(const wstring&); ~wstring(); }; }

namespace std { template<class T> class vector { public:
 int allocator; T* first; T* last; T* end;
 vector(unsigned); void push_back(const T&); void _Tidy() throw(); ~vector() { _Tidy(); }
 unsigned size() const { return first == 0 ? 0 : last-first; }
 bool empty() const { return size()==0; }
 T* begin() { T* p=first; if (p > last) _invalid_parameter_noinfo(); return p; }
 T& operator[](unsigned i) { T* p=begin()+i; if (p>=last) _invalid_parameter_noinfo(); return *p; }
 }; }
class String : public std::wstring { public:
 __forceinline String(const wchar_t* s):std::wstring(s){}
 __forceinline String(const char* s):std::wstring(s){}
 __forceinline String(const String& s):std::wstring(s){}
 long WideToLongSigned(); };
namespace ECBase { class ECString : public String { public:
 __forceinline ECString(const wchar_t* s):String(s){}
 __forceinline ECString(const char* s):String(s){}
}; }
class XML_Document_Node { public: ECBase::ECString& GetAttribute(const ECBase::ECString&, const ECBase::ECString&); };
namespace Gff4 {  class FlatFile { public: int AppendUIntArray(unsigned, unsigned*); }; class FlatRef { public: FlatFile* file; TemplateView GetTemplateView(); void SetStringField(unsigned, void*); void* GetFieldPtr(void*); void SetByteField(void*, const unsigned char*); void SetDword4Field(void*, const unsigned*); void SetOffsetField(void*, unsigned);
 __forceinline void SetByteFieldById(unsigned id, const unsigned char& value) { SetByteField(GetTemplateView().FindFieldById(id), &value); } }; }
extern ECBase::ECString g_emptyString;
class GraphicsStructures { public: void ReadXMLNodeMesh(XML_Document_Node*, Gff4::FlatRef*, bool); void ParseVector4Text(const std::wstring&, float*); };
void Gff4::FlatRef::SetByteField(void* field, const unsigned char* value) { if (field) *(unsigned char*)GetFieldPtr(field) = *value; }
// FUNCTION: 0x0059E5F0
void GraphicsStructures::ReadXMLNodeMesh(XML_Document_Node* node, Gff4::FlatRef* out, bool flag) {
 out->SetStringField(6000, &node->GetAttribute(ECBase::ECString(L"Name"), g_emptyString));
 if (!flag) return;
 ECBase::ECString* bones = &node->GetAttribute(ECBase::ECString(L"BonesUsed"), g_emptyString);
 if (bones->length) {
  wchar_t* cursor = bones->capacity >= 8 ? bones->data.ptr : bones->data.buf;
  std::vector<unsigned> values(0);
  while (*cursor) { unsigned v = wcstol(cursor, &cursor, 10); values.push_back(v); }
  unsigned offset = out->file->AppendUIntArray(values.size(), values.size() > 0 ? &values[0] : 0);
  out->SetOffsetField(out->GetTemplateView().FindFieldById(0x186f), offset);
 }
 String mesh(node->GetAttribute(ECBase::ECString(L"MeshName"), g_emptyString));
 if (mesh.length > 0) out->SetStringField(0x18a3, &mesh);
 out->SetStringField(0x1776, &node->GetAttribute(ECBase::ECString(L"MeshGroupName"), g_emptyString));
 out->SetStringField(0x1774, &node->GetAttribute(ECBase::ECString(L"ID"), g_emptyString));
 out->SetStringField(0x1771, &node->GetAttribute(ECBase::ECString(L"MaterialObject"), g_emptyString));
 out->SetStringField(0x1772, &node->GetAttribute(ECBase::ECString(L"MaterialLibrary"), g_emptyString));
 out->SetByteFieldById(0x1820, ((String*)&node->GetAttribute(ECBase::ECString(L"CastRuntimeShadow"), ECBase::ECString("1")))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x1821, ((String*)&node->GetAttribute(ECBase::ECString(L"CastBakedShadow"), ECBase::ECString("1")))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x18a0, ((String*)&node->GetAttribute(ECBase::ECString(L"ReceiveRuntimeShadow"), ECBase::ECString("1")))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x189d, ((String*)&node->GetAttribute(ECBase::ECString(L"ReceiveBakedShadow"), ECBase::ECString("1")))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x1831, ((String*)&node->GetAttribute(ECBase::ECString(L"CutAway"), g_emptyString))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x1832, ((String*)&node->GetAttribute(ECBase::ECString(L"PunchThrough"), g_emptyString))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x18c4, ((String*)&node->GetAttribute(ECBase::ECString(L"UseVariationTint"), g_emptyString))->WideToLongSigned() != 0);
 out->SetByteFieldById(0x18ca, ((String*)&node->GetAttribute(ECBase::ECString(L"DefaultHidden"), g_emptyString))->WideToLongSigned() != 0);
 bool value = ((String*)&node->GetAttribute(ECBase::ECString(L"IsVFXMesh"), ECBase::ECString(L"0")))->WideToLongSigned() != 0;
 if (value > 0) { float color[4] = {0.0,0.0,0.0,0.0}; ParseVector4Text(node->GetAttribute(ECBase::ECString(L"MaterialColor"), ECBase::ECString("1 1 1 1")), color); out->SetDword4Field(out->GetTemplateView().FindFieldById(0x18bf), (unsigned*)color); }
 out->SetByteField(out->GetTemplateView().FindFieldById(0x18be), (const unsigned char*)&value);
}
