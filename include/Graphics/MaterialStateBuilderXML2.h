#pragma once
// Keep the verified string implementation separate from the legacy caller string helpers.
#define std MaterialStateBuilderECStringStd
#include "ECBase/ECString.h"
#undef std
#include <stdlib.h>
#include <wchar.h>
#include "XMLParser2/IBuilder.h"
namespace ECMemory { void __cdecl operator_delete(void*); }
namespace MaterialStateStorage {
template<class C> class basic_string {
public:
    int pad0;
    int buf[4];
    unsigned size, cap;
    basic_string(const wchar_t* s) { cap=7; size=0; *(wchar_t*)buf=0; assign(s,wcslen(s)); }
    __forceinline basic_string(wchar_t* s) { cap=7; size=0; *(wchar_t*)buf=0; assign(s,wcslen(s)); }
    __forceinline basic_string(const wchar_t* s,unsigned n) { cap=7; size=0; *(wchar_t*)buf=0; assign(s,n); }
    __forceinline ~basic_string() { if(cap>=8) ECMemory::operator_delete(*(void**)buf); cap=7; size=0; *(wchar_t*)buf=0; }
    basic_string& assign(const wchar_t*,unsigned);
};
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(wchar_t*);
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    void Assign(const wchar_t*);
};
template<class T> class vector {
public:
    T* first; T* last; T* end;
    vector(int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    T& back();
    void pop_back();
    bool empty() const;
    void push_back(const basic_string<wchar_t>&);
};
}
// MaterialBuilderTemp uses the caller's existing string declaration.
#pragma push_macro("DAO_DECL_WSTRING")
#define DAO_DECL_WSTRING
#include "Graphics/MaterialBuilderTemp.h"
#pragma pop_macro("DAO_DECL_WSTRING")

// The standalone XML header carries private dependency declarations.
#define wstring MaterialStateBuilderXMLBaseWstring
#define IBuilder MaterialStateBuilderXMLBaseIBuilder
#include "XMLParser2/XMLBuilderBase.h"
#undef IBuilder
#undef wstring
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    union { T* ptr; int pad[2]; };
    SynchSafePointer(void*);
    template<class U> SynchSafePointer(SynchSafePointer<U>*);
    SynchSafePointer(int);
    T* operator->();
    void* GetDword_0x0();
    void* Assign(void*);
    void Release();
    void MakeWeak();
    template<class U> SynchSafePointer& operator=(const SynchSafePointer<U>&);
    ~SynchSafePointer() { Release(); }
};
}
namespace String {
int EqualsNoCase(const MaterialStateStorage::wstring*, const MaterialStateStorage::basic_string<wchar_t>&);
int __cdecl EqualsNoCase(const MaterialStateStorage::wstring*, const MaterialStateStorage::basic_string<wchar_t>*);
}
class Stub {
public:
    void* GetDword_0x0();
    static int ReturnMinusOne();
    void NoOp();
};
namespace XMLParser2 {

class IParserSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void* CreateParser();
};
}
extern "C" {
bool __cdecl XML_ParserReset(void*, void*);
void __cdecl XML_SetUserData(void*, void*);
void __cdecl XML_SetElementHandler(void*, void*, void*);
void __cdecl XML_SetCharacterDataHandler(void*, void*);
}
namespace Graphics {

class MaterialState {
public:
    char pad0[0x5c];
    Multithreading::SynchSafePointer<int> weak;
    char pad1[0x38];
    MaterialState(void*, int);
    void AddDeviceState(void*, void*);
    void AddSamplerState(int, void*, void*, void*);
    void IsValid();
};
class MaterialStateBuilderXML2 : public XMLParser2::IBuilder {
public:
    virtual ~MaterialStateBuilderXML2();
    virtual void StartElement(unsigned short*, unsigned short**);
    virtual void EndElement(unsigned short*);
    virtual void CharacterData(const wchar_t*, int) {}
    virtual void ReadAttributes(unsigned short**);
    virtual Multithreading::SynchSafePointer<int> TakeResult();
    MaterialStateBuilderXML2(void*, void*);
    Multithreading::SynchSafePointer<MaterialBuilderTemp> synch;
    MaterialStateStorage::vector<MaterialStateStorage::wstring> lists;
    int pad18;
    unsigned char flag1C;
    unsigned char pad1D[3];
    void* deviceHandle;
    MaterialStateStorage::wstring s24, s40, s5c, s78;
    MaterialStateStorage::wstring s94;
    int unkB0;
    void* xmlParser;
    unsigned char unkB8;
};
}

