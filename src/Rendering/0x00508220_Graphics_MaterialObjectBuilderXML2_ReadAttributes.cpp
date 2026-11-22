#include <wchar.h>
#include <stdlib.h>
#include "Math/VectorUA4f.h"
namespace Math { class Vector4f { public: float x,y,z,w; }; }
namespace ECBase { class ECString { public: int pad[5]; unsigned length, capacity; bool EqualsNoCase(ECString*); bool EqualsNoCase(const wchar_t*); }; }
namespace std {
class wstring : public ECBase::ECString { public: wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
template<class T> class vector { public: T* first; T* last; T* end; T* back(); void push_back(const T&); void Clear(bool); };
template<class T> class char_traits; template<class T> class allocator;
class ios_base { public: ~ios_base(); int pad[0x22]; };
template<class T, class Traits=char_traits<T> > class basic_istream { public: basic_istream& operator>>(float&); };
template<class T, class Traits=char_traits<T>, class Alloc=allocator<T> > class basic_stringstream : public ios_base { public: basic_stringstream(); };
}
namespace Core { class WideIostream { public: void* WideIostreamClearAndWrite(wchar_t*); }; }
unsigned char __fastcall FUN_004D29D0(std::basic_istream<wchar_t>*);
namespace Graphics {
class MaterialObject { public: void* AssignWString_0x1C(const void*); };
class MaterialObjectBuilderXML2 { public: virtual ~MaterialObjectBuilderXML2(); MaterialObject* materialObject; std::vector<std::wstring> v08; int pad14; bool hasObject; char pad19[3]; void* device1c; unsigned char f20,f21,f22,f23,f24,f25,f26,f27,f28; char pad29[3]; std::wstring s2c,s48,s64; float matrix[16]; std::vector<Math::Vector4f> v0c0; int padcc; float vec[4]; float value; int fE4; void ReadAttributes(const wchar_t**); };
}
// FUNCTION: 0x00508220
void Graphics::MaterialObjectBuilderXML2::ReadAttributes(const wchar_t** attributes) {
 int i=0;
 if (!attributes[0]) return;
 do {
  if (!materialObject) break;
  ECBase::ECString* p=v08.back();
  if (_wcsicmp(attributes[i],L"Name")==0 || _wcsicmp(attributes[i],L"ID")==0) {
   if (p->EqualsNoCase(&std::wstring(L"MaterialObject"))) materialObject->AssignWString_0x1C(&std::wstring(attributes[i+1]));
   else if (p->EqualsNoCase(&std::wstring(L"Texture")) || p->EqualsNoCase(&std::wstring(L"Vector4f")) || p->EqualsNoCase(&std::wstring(L"Vector4fArray")) || p->EqualsNoCase(&std::wstring(L"Matrix4x4f")) || p->EqualsNoCase(&std::wstring(L"Float")) || p->EqualsNoCase(&std::wstring(L"Material")) || p->EqualsNoCase(&std::wstring(L"Override")) || p->EqualsNoCase(&std::wstring(L"SoundType")) || p->EqualsNoCase(&std::wstring(L"DefaultSemantic"))) { s2c=std::wstring(attributes[i+1]); f20=1; }
  } else if (_wcsicmp(attributes[i],L"ResName")==0) {
   if (p->EqualsNoCase(&std::wstring(L"Texture"))) { s48=std::wstring(attributes[i+1]); f21=1; }
  } else if (_wcsicmp(attributes[i],L"RequiresID")==0) {
   if (p->EqualsNoCase(&std::wstring(L"Texture"))) { if (std::wstring(attributes[i+1]).EqualsNoCase(L"true") == true) f28=1; }
  } else if (_wcsicmp(attributes[i],L"Value")==0) {
   if (p->EqualsNoCase(&std::wstring(L"Vector4fArray"))) {
    std::basic_stringstream<wchar_t> stream; ((Core::WideIostream*)&stream)->WideIostreamClearAndWrite((wchar_t*)attributes[i+1]); v0c0.Clear(false);
    while (FUN_004D29D0((std::basic_istream<wchar_t>*)&stream)!=1) { Math::VectorUA4f v(0,0,0,0); std::basic_istream<wchar_t>& in=*(std::basic_istream<wchar_t>*)&stream; in>>v.x; in>>v.y; in>>v.z; in>>v.w; v0c0.push_back(*(Math::Vector4f*)&v); } f25=1;
   } else if (p->EqualsNoCase(&std::wstring(L"Vector4f"))) {
    std::basic_stringstream<wchar_t> stream; ((Core::WideIostream*)&stream)->WideIostreamClearAndWrite((wchar_t*)attributes[i+1]); std::basic_istream<wchar_t>& in=*(std::basic_istream<wchar_t>*)&stream; in>>vec[0]; in>>vec[1]; in>>vec[2]; in>>vec[3]; f24=1;
   } else if (p->EqualsNoCase(&std::wstring(L"Matrix4x4f"))) {
    std::basic_stringstream<wchar_t> stream; ((Core::WideIostream*)&stream)->WideIostreamClearAndWrite((wchar_t*)attributes[i+1]); std::basic_istream<wchar_t>& in=*(std::basic_istream<wchar_t>*)&stream;
    in>>matrix[0];
    in>>matrix[1];
    in>>matrix[2];
    in>>matrix[3];
    in>>matrix[4];
    in>>matrix[5];
    in>>matrix[6];
    in>>matrix[7];
    in>>matrix[8];
    in>>matrix[9];
    in>>matrix[10];
    in>>matrix[11];
    in>>matrix[12];
    in>>matrix[13];
    in>>matrix[14];
    in>>matrix[15];
    f26=1;
   } else if (p->EqualsNoCase(&std::wstring(L"SoundType"))) { fE4=_wtoi(attributes[i+1]); f23=1; }
   else if (p->EqualsNoCase(&std::wstring(L"Float"))) { value=(float)_wtof(attributes[i+1]); f22=1; }
  }
  i+=2;
 } while (attributes[i]);
}



