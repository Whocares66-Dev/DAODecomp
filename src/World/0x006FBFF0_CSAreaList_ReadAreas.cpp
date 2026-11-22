#include "ResRef.h"

namespace std {
class wstring {
public:
    int unk0;
    wchar_t buffer[8];
    unsigned length, capacity;

    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    unsigned rfind(wchar_t);
    wstring substr(unsigned, unsigned);
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;

    void resize(unsigned);
    void push_back(const T&);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
};
}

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
    std::wstring defaultValue;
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
        Entry() : id(-1) {}
    };

    std::vector<Entry> entries;
    int updateCursor, buildCursor;

    void CollectPRCScripts();
    int ReadAreas(void*);
};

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
    if (e.first && e.last - e.first)
        e.resize(0);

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
            &g_clientExoApp->BuildModuleFolder(ECBase::ECString(L"OVERRIDE"), 0),
            &ECBase::ECString(L"are"), 0, &g_emptyString);
        if (!names.count)
            return 0;

        entry.id = -1;
        std::wstring name;
        while (names.count) {
            name = names.PopFront();
            name = name.substr(0, name.rfind(L'.'));
            ((CResRef*)&entry.ref)->SetFromWString(name);
            e.push_back(entry);
        }
    }

    updateCursor = 0;
    buildCursor = 0;
    return 1;
}
