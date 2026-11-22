#include "ResRef.h"
// Supplement string overloads absent from the shared header.
#include <windows.h>
#include <xstring>
#pragma push_macro("replace")
#define replace(...) replace(__VA_ARGS__); unsigned rfind(wchar_t); basic_string& operator=(const basic_string&)
#pragma optimize("", off)
#define throw(...)
#pragma push_macro("__forceinline")
#define __forceinline basic_string(const wchar_t*); template<class Unused> __pragma(pop_macro("__forceinline"))
#include "ECBase/ECString.h"

#undef throw
#pragma optimize("", on)
#pragma pop_macro("replace")

#pragma pack(push, 1)
class CResRef {
public:
    char data[65];

    __forceinline CResRef(const char* s) { FromCString(s); }
    CResRef CopyLowered(const ResRef&);
    void* FromCString(const char*);
    CResRef SetFromWString(const std::wstring&);
};
#pragma pack(pop)

struct WideString : std::wstring {
    __forceinline WideString(const wchar_t* s) : std::wstring(s) {}
    __forceinline ~WideString() {}
};

struct StackString : std::wstring {
    wchar_t stackBuffer[0];
    __forceinline StackString() {}
    __forceinline ~StackString() {}
    using std::wstring::operator=;
};

namespace Core {
template<class T> class ListQueue {
public:
    int unk0, unk4, count;
    T PopFront();
};
}

namespace ECResMan {
class NameList : public Core::ListQueue<std::wstring> {
public:
    StackString defaultValue;
    NameList(std::wstring);
    ~NameList();
};

class ResMan {
public:
    bool ListNames(void*, std::wstring*, void*, void*, std::wstring*);
};
ResMan* Manager();
}

class CClientExoApp {
public:
    std::wstring BuildModuleFolder(const std::wstring&, int);
};
extern CClientExoApp* g_clientExoApp;
extern std::wstring g_emptyString;

class CResGFF {
public:
    char pad0[0x5c];
    void* unk5C;
    char pad1[0x54];

    int GetRootStruct(unsigned*);
    int GetList(void*, unsigned*, char*);
    unsigned GetListCount(void*);
    int GetListElement(unsigned*, void*, unsigned);
    unsigned ReadFieldDWORD(void*, char*, int*, unsigned);
    ResRef ReadFieldCResRef(void*, char*, int*, const CResRef&);
};

class CSAreaList : public CResGFF {
public:
    struct Entry {
        unsigned id;
        ResRef ref;
        __forceinline Entry() : id(-1) {}
    };

    std::vector<Entry> entries;
    int updateCursor, buildCursor;

    void CollectPRCScripts();
    int ReadAreas(void*);
};

template<class T> struct VectorAccess : std::vector<T> {
    static __forceinline bool HasEntries(std::vector<T>& v) {
        T* std::vector<T>::* first = &VectorAccess::_Myfirst;
        T* std::vector<T>::* last = &VectorAccess::_Mylast;
        return v.*first && (v.*last - v.*first);
    }
};


#pragma inline_depth(0)
// FUNCTION: 0x006FBFF0
int CSAreaList::ReadAreas(void*)
{
    unsigned element;
    int ok;
    unsigned root;
    Entry entry;
    struct {
        unsigned root;
        char label[16];
    } list;

    CollectPRCScripts();
    std::vector<Entry>& e = entries;
    if (VectorAccess<Entry>::HasEntries(e))
        {
        typedef void (std::vector<Entry>::*HeaderResize)(unsigned, Entry);
        typedef void (std::vector<Entry>::*CallerResize)(unsigned);
        (e.*reinterpret_cast<CallerResize>(static_cast<HeaderResize>(&std::vector<Entry>::resize)))(0);
    }

    void* loaded = unk5C;
    if (loaded) {
        GetRootStruct(&root);
        if (GetList(&list, &root, "Area_List")) {
            int count = GetListCount(&list);
            for (int i = 0; i < count; ++i) {
                GetListElement(&element, &list, i);
                entry.id = ReadFieldDWORD(&element, "Area_ID", &ok, -1);
                CResRef* ref = (CResRef*)&entry.ref;
                ref->CopyLowered(ReadFieldCResRef(
                    &element, "Area_Name", &ok, CResRef("")));
                if (ok)
                    e.push_back(entry);
            }
        }
    } else {
        ECResMan::NameList names((std::wstring()));
        ECResMan::Manager()->ListNames(
            &names,
            &g_clientExoApp->BuildModuleFolder(WideString(L"OVERRIDE"), 0),
            &WideString(L"are"), 0, &g_emptyString);
        if (!names.count)
            return 0;

        entry.id = -1;
        StackString name;
        while (names.count) {
            name = names.PopFront();
            name = ((const std::wstring&)name).substr(0u, name.rfind(L'.'));
            ((CResRef*)&entry.ref)->SetFromWString(name);
            e.push_back(entry);
        }
    }

    updateCursor = 0;
    buildCursor = 0;
    return 1;
}
