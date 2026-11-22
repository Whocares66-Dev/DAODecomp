#include <wchar.h>
namespace ECBase { class ECString { public: int pad[5]; unsigned length, capacity; bool EqualsNoCase(ECString*); ECString* Assign(const wchar_t*); }; }
namespace std { class wstring : public ECBase::ECString { public: wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); }; template<class T> class vector { public: T* first; T* last; T* end; T* back(); void pop_back(); }; }
class Stub { public: Stub* GetAddress_0x8(); Stub* GetDword_0x0(); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(ECBase::ECString*); };
namespace Graphics {
class MaterialObject { public: Stub* GetAddress_0x8(); void AddTextureRequest(void*,void*); void SetTextureParameterByName(void*,void*); void SetVector4Parameter(void*,void*); void SetVector4ArrayParameter(void*,void*); void SetMatrixParameter(void*,void*); void SetMaterial(void*); void SetSemantic(void*); void SetSoundTypeParameter(void*,unsigned); void SetOverride(const std::wstring&); void SetFloatParameter(void*,float); };
class MaterialObjectBuilderXML2 { public: virtual ~MaterialObjectBuilderXML2(); void EndElement(const wchar_t*); MaterialObject* materialObject; std::vector<std::wstring> v08; int pad14; bool hasObject; char pad19[3]; void* device1c; unsigned char f20,f21,f22,f23,f24,f25,f26,f27,f28; char pad29[3]; std::wstring s2c,s48,s64; int matrix[16]; std::vector<int> v0c0; int padcc; int vec[4]; float value; int fE4; void* parserHandle; unsigned char fEC; };
}
// FUNCTION: 0x005077F0
void Graphics::MaterialObjectBuilderXML2::EndElement(const wchar_t* name) {
 if (_wcsicmp(name,L"Meta") == 0) { fEC=0; return; }
 if (!materialObject) { v08.pop_back(); return; }
 ECBase::ECString* p = v08.back();
 if (p->EqualsNoCase(&std::wstring(L"Texture"))) { if (f20 && f21) { if (f28 == 1) materialObject->AddTextureRequest(&s2c,&s48); else materialObject->SetTextureParameterByName(&s2c,&s48); } }
 else if (p->EqualsNoCase(&std::wstring(L"Vector4f"))) { if (f20 && f24) materialObject->SetVector4Parameter(&s2c,vec); }
 else if (p->EqualsNoCase(&std::wstring(L"Vector4fArray"))) { if (f20 && f25) materialObject->SetVector4ArrayParameter(&s2c,&v0c0); }
 else if (p->EqualsNoCase(&std::wstring(L"Matrix4x4f"))) { if (f20 && f26) materialObject->SetMatrixParameter(&s2c,matrix); }
 else if (p->EqualsNoCase(&std::wstring(L"Material"))) { if (f20) materialObject->SetMaterial(&s2c); }
 else if (p->EqualsNoCase(&std::wstring(L"DefaultSemantic"))) { if (f20) s64=s2c; }
 else if (p->EqualsNoCase(&std::wstring(L"SoundType"))) { if (f20 && f23) materialObject->SetSoundTypeParameter(&s2c,fE4); }
 else if (p->EqualsNoCase(&std::wstring(L"Override"))) { if (f20) materialObject->SetOverride(s2c); }
 else if (p->EqualsNoCase(&std::wstring(L"Float"))) { if (f20 && f22) materialObject->SetFloatParameter(&s2c,value); }
 else if (p->EqualsNoCase(&std::wstring(L"MaterialObject"))) { if (s64.length > 0) { materialObject->SetSemantic(materialObject->GetAddress_0x8()->GetDword_0x0()->v6(&s64)); s64.Assign(L""); } }
 v08.pop_back(); f20=0; f21=0; f22=0; f23=0; f24=0; f25=0; f26=0; hasObject=1; f28=0;
}

