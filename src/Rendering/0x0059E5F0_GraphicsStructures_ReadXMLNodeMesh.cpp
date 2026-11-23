#define wstring internal_wstring
#include "Gff4/FlatRef.h"
#undef wstring
#include <stdlib.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { class wstring { public: int pad; union { wchar_t buf[8]; wchar_t* ptr; } data; unsigned length, capacity; wstring(const wchar_t*); wstring(const char*); wstring(const wstring&); ~wstring(); }; }

// These vector members are compiled separately in the executable.
template<> std::vector<unsigned int>::vector(unsigned int);
template<> void std::vector<unsigned int>::push_back(const unsigned int&);
template<> void std::vector<unsigned int>::_Tidy() throw();
// This caller checks the raw-pointer iterator bounds before taking element zero.
__forceinline unsigned int* UIntArrayFirst(std::vector<unsigned int>& values) {
 unsigned int* p = ((unsigned int**)&values)[1];
 if (p > ((unsigned int**)&values)[2]) _invalid_parameter_noinfo();
 if (p >= ((unsigned int**)&values)[2]) _invalid_parameter_noinfo();
 return p;
}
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
  unsigned offset = out->file->AppendUIntArray(values.size(), values.size() > 0 ? UIntArrayFirst(values) : 0);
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
