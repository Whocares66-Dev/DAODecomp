#pragma once
#include <wchar.h>
#include <stdlib.h>
#include "Math/VectorUA4f.h"

namespace ECBase {
class ECString {
public:
    int pad[5];
    unsigned length, capacity;
    bool EqualsNoCase(ECString*);
    bool EqualsNoCase(const wchar_t*);
    ECString* Assign(const wchar_t*);
};
}
namespace Math { class Vector4f { public: float x,y,z,w; }; }
namespace std {
class wstring : public ECBase::ECString {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
template<class T> class vector {
public:
    T* first; T* last; T* end;
    vector(unsigned count = 0);
    ~vector();
    T* back();
    void pop_back();
    void push_back(const T&);
    void Clear(bool);
};
template<> class vector<Math::Vector4f> {
public:
    Math::Vector4f* first; Math::Vector4f* last; Math::Vector4f* end;
    vector(unsigned count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const Math::Vector4f&);
    void Clear(bool);
};
}
class Stub {
public:
    Stub* GetAddress_0x8();
    Stub* GetDword_0x0();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void* v6(ECBase::ECString*);
};
namespace XMLParser2 {
class IBuilder {
public:
    virtual ~IBuilder() {}
    virtual void StartElement(const wchar_t*, const wchar_t**) = 0;
    virtual void EndElement(const wchar_t*) = 0;
    virtual void CharacterData(const wchar_t*, int) = 0;
};
class XMLBuilderBase {
public:
    static void __cdecl StartElementCallback(void*, const wchar_t*, const wchar_t**);
    static void __cdecl EndElementCallback(void*, const wchar_t*);
    static void __cdecl CharacterDataCallback(void*, const wchar_t*, int);
};
}
class XmlSource {
public:
    virtual void* vf0();
    virtual void* vf4();
    virtual void* GetParser();
};
namespace Graphics {
class MaterialObject {
public:
    int pad[0x158 / 4];
    MaterialObject(void*, int);
    bool ApplyMaterialDefaults();
    Stub* GetAddress_0x8();
    void AddTextureRequest(void*,void*);
    void SetTextureParameterByName(void*,void*);
    void SetVector4Parameter(void*,void*);
    void SetVector4ArrayParameter(void*,void*);
    void SetMatrixParameter(void*,void*);
    void SetMaterial(void*);
    void SetSemantic(void*);
    void SetSoundTypeParameter(void*,unsigned);
    void SetOverride(const std::wstring&);
    void SetFloatParameter(void*,float);
    void* GetResourceContext();
    void* AssignWString_0x1C(const void*);
};
class MaterialObjectBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~MaterialObjectBuilderXML2();
    virtual void StartElement(const wchar_t*, const wchar_t**);
    virtual void EndElement(const wchar_t*);
    virtual void CharacterData(const wchar_t*, int);
    virtual MaterialObject* TakeMaterialObject();
    virtual void ReadAttributes(const wchar_t**);
    MaterialObjectBuilderXML2(void* parser, void* materialObject);
    MaterialObjectBuilderXML2(XmlSource* parser, void* device);

    MaterialObject* materialObject;                 // +04
    std::vector<std::wstring> v08;
    int pad14;
    union { bool hasObject; unsigned char f18; };
    unsigned char pad19[3];
    void* device1c;
    unsigned char f20,f21,f22,f23,f24,f25,f26,f27,f28;
    unsigned char pad29[3];
    std::wstring s2c,s48,s64;
    float matrix[16];                              // +80
    std::vector<Math::Vector4f> v0c0;
    int padcc;
    float vec[4];                                  // +D0
    float value;
    int fE4;
    void* parserHandle;
    unsigned char fEC;
};
}
