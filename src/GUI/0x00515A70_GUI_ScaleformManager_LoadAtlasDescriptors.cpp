#include "Messages/MessageReceiver.h"

// The atlas header carries its own legacy STL declarations.
#define std ScaleformAtlasStd
#include "GUI/ScaleformAtlas.h"
#undef std

void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    void* proxy; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size, capacity;
};

template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void push_back(const T& value);
    __forceinline unsigned size() const { return first == 0 ? 0 : static_cast<unsigned>(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    int proxy;
    T* first;
    T* last;
    T* end;
};
}

namespace std {
template<class T> struct _Tree_iterator { int* volatile node; int* elem; };
template<class A, class B> struct pair { A first; B second; pair(); };
}
extern std::wstring g_emptyString;

namespace ECBase {
class ECString : public std::wstring {
public:
    int Find(const wchar_t* s, unsigned pos);
};
template<> class ECDynArray<std::wstring> : public std::vector<std::wstring> {
public:
    ECDynArray() : std::vector<std::wstring>(0) {}
    void InsertAt(const std::wstring& value, unsigned index);
    static std::wstring s_default;
    __forceinline unsigned Count() const { return size(); }
    __forceinline std::wstring& operator[](unsigned i) {
        return i < Count() ? std::vector<std::wstring>::operator[](i) : s_default;
    }
};
}

namespace ECBase {
template<class T> class ECList {
public:
    void ListFrontOrDefault(void* out);
    void* GetNext_0xC(int* it);
    int unk0; void* unk4; int unk8;
};
}
namespace ECResMan {
class ResMan {
public:
    bool ListNames(void* a0, std::wstring* name, void* a2, void* a3, std::wstring* filter);
};
class NameList : public ECBase::ECList<std::wstring> {
public:
    NameList(std::wstring n);
    ~NameList();
    char padC[28];
};
ResMan* __cdecl Manager();
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    char pad8[0xd0 - 8];
    ScaleformAtlas atlas;
    void LoadAtlasDescriptors();
};
}

__forceinline ECBase::ECString* CurrentName(std::pair<std::_Tree_iterator<std::wstring>, volatile bool>& it, bool valid, ECResMan::NameList& names)
{
    if (valid) {
        int* node = it.first.node;
        if (!node) _invalid_parameter_noinfo();
        int* elem = static_cast<int* volatile&>(it.first.elem);
        if (elem == (int*)node[1]) _invalid_parameter_noinfo();
        return (ECBase::ECString*)((char*)elem + 8);
    }
    return reinterpret_cast<ECBase::ECString*>(names.padC);
}

// FUNCTION: 0x00515A70
void GUI::ScaleformManager::LoadAtlasDescriptors()
{
    ECBase::ECDynArray<std::wstring> atl;
    ECBase::ECDynArray<std::wstring> ats;
    ECResMan::NameList names((std::wstring()));
    {
        std::wstring xml(L"xml");
        ECResMan::Manager()->ListNames(&names, &g_emptyString, &xml, 0, &g_emptyString);
    }

    std::pair<std::_Tree_iterator<std::wstring>, volatile bool> it;
    names.ListFrontOrDefault(&it);
    while (bool valid = it.second) {
        ECBase::ECString* value = CurrentName(it, valid, names);
        if (value->Find(L"atl_shared_", 0) != -1) {
            atl.InsertAt(*value, 0);
        } else {
            std::vector<std::wstring>* target;
            if (value->Find(L"atl_", 0) != -1) target = &atl;
            else if (value->Find(L"ats_", 0) != -1) target = &ats;
            else goto next;
            target->push_back(*value);
        }
    next:
        names.GetNext_0xC((int*)&it);
    }
    atlas.Clear();
    
    for (unsigned i = 0; i < ats.Count(); ++i) {
        atlas.LoadAtlasFile(&ats[i]);
    }
    for (unsigned i = 0; i < atl.Count(); ++i) {
        atlas.LoadAtlasFile(&atl[i]);
    }
}
