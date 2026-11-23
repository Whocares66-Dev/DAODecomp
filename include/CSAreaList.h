#pragma once
#include <windows.h>
#define wstring HeaderWideString
#include <xstring>
#pragma push_macro("replace")
#define replace(...) replace(__VA_ARGS__); unsigned rfind(wchar_t); basic_string& operator=(const basic_string&)
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#ifndef DAO_AREA_USE_STL_VECTOR
#define vector HeaderVector
#endif
#include "ECBase/ECString.h"
#undef vector
#undef wstring
#undef DAO_EXTERNAL_WSTRING_OPERATIONS
#pragma pop_macro("replace")
#include "ResRef.h"

namespace std {
#ifndef DAO_AREA_EXTERNAL_WSTRING
class wstring {
public:
    int unk0;
    union { wchar_t buffer[8]; wchar_t* heap; };
    unsigned _Mysize, _Myres;
    wstring(); wstring(const wchar_t*); wstring(const char*); wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
    unsigned rfind(wchar_t);
    wstring substr(unsigned,unsigned) const;
};
#endif
}
class CResRef;
// CResLST.h supplies the layout. ReadAreas also uses these nonvirtual GFF readers.
#pragma push_macro("unkB0")
#define unkB0 unkB0; \
    int GetRootStruct(unsigned*); \
    int GetList(void*, unsigned*, char*); \
    unsigned GetListCount(void*); \
    int GetListElement(unsigned*, void*, unsigned); \
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned); \
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&)
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "CResLST.h"
#undef DAO_ADOPT_AREA_LOAD_TYPES
#pragma pop_macro("unkB0")
namespace ECBase { template<class T> class ECDynArray; }
namespace std {

#ifndef DAO_AREA_USE_STL_VECTOR
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst; T* _Mylast; T* _Myend;

    vector(unsigned);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    void resize(unsigned);
    void resize(unsigned, T);
    void push_back(const T&);
    __forceinline unsigned size() const { return _Myfirst == 0 ? 0 : unsigned(_Mylast-_Myfirst); }
    __forceinline T* First() { return _Myfirst; }
    __forceinline T& CheckedAt(unsigned i) { if(i>=size()) _invalid_parameter_noinfo(); return _Myfirst[i]; }
    __forceinline T& operator[](unsigned i) { if(i<size()) return CheckedAt(i); return ECBase::ECDynArray<T>::s_default; }
    __forceinline T* At(unsigned i) { return reinterpret_cast<ECBase::ECDynArray<T>*>(this)->At(i); }
    __forceinline T* AtInline(unsigned i) { return &(*this)[i]; }
};
template<> class vector<unsigned int> {
public:
    int _Alval;
    unsigned int* _Myfirst;
    unsigned int* _Mylast;
    unsigned int* _Myend;
    int size();
    unsigned int& Checked(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    unsigned int Count() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    unsigned int& operator[](unsigned int i);
};
#endif
template<> class vector<wstring> {
public:
    int unk0; wstring* first; wstring* last; wstring* end;
    vector(unsigned); ~vector();
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline wstring& operator[](unsigned i) { if(i>=size()) _invalid_parameter_noinfo(); return first[i]; }
    void push_back(const wstring&);
};
#ifndef DAO_AREA_USE_STL_VECTOR
#ifndef DAO_LIST_SWAP_TYPES
template<> class vector<HeaderWideString> {
public:
    int unk0; HeaderWideString* first; HeaderWideString* last; HeaderWideString* end;
    vector(unsigned); ~vector();
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline HeaderWideString& operator[](unsigned i) { if(i>=size()) _invalid_parameter_noinfo(); return first[i]; }
    void push_back(const HeaderWideString&);
};
#endif
#endif
}
class CCArea;
#pragma pack(push, 1)
class CResRef {
public:
    char data[65];
    __forceinline operator ResRef*() { return reinterpret_cast<ResRef*>(this); }
    // Resource references use the implicit bytewise copy constructor.
    __forceinline CResRef(const char* s) { FromCString(s); }
    CResRef CopyLowered(const ResRef&);
    void* FromCString(const char*);
    CResRef SetFromWString(const std::wstring&);
};
#pragma pack(pop)
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline explicit ECDynArray(unsigned count) : std::vector<T>(count) {}
    __forceinline ~ECDynArray() {}
    static T s_default;
    __forceinline T* First() { return this->_Myfirst; }
    __forceinline T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::CheckedAt(i);
        return s_default;
    }
    T* VectorAt(unsigned);
    T* At(unsigned);
    __forceinline T* AtInline(unsigned i) { return &(*this)[i]; }
};
}
#ifndef DAO_AREA_USE_STL_VECTOR
namespace std {
__forceinline unsigned int& vector<unsigned int>::operator[](unsigned int i) {
    if (i < Count()) return Checked(i);
    return ECBase::ECDynArray<unsigned int>::s_default;
}
}
#endif
class CSAreaList : public CResLST {
public:
    CSAreaList(CResRef name);
    virtual ~CSAreaList(); // vtable slot 0
    __forceinline void* GetLoadedData() const { return reinterpret_cast<void*>(CResGFF::unk5C); }
    __declspec(property(get=GetLoadedData)) void* unk5C;
    struct Entry {
        unsigned id;
        ResRef ref;
        __forceinline Entry() : id(-1) {}
        __forceinline Entry& operator=(const Entry& rhs) {
            id = rhs.id;
            reinterpret_cast<CResRef*>(&ref)->CopyLowered(rhs.ref);
            return *this;
        }
    };
    unsigned GetEntryCount();
    void RunPRCScripts();
    int WriteNextAreaToSave();
    void RestoreStateOnAreas();
    int UpdateStep();
    CCArea* GetAreaById(unsigned);
    void* GetAreaByIndex(int);
    unsigned FindArea(ECBase::ECString*);
    int FindAreaIndexById(unsigned);
    int LoadAreas();
    void PrepareSaveStructs();
    int CollectPRCScripts();
    int ReadAreas(void*);
    __forceinline ResRef GetResRef() const { return ref68; }
    std::vector<Entry> entries; // B4
    int updateCursor; // C4
    int buildCursor; // C8
    std::vector<std::wstring> prcScripts; // CC
    unsigned char prcScriptsRan; // DC
};
typedef char CSAreaList_size[sizeof(CSAreaList)==0xe0?1:-1];




