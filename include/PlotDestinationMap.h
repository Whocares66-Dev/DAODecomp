#pragma once
#ifdef std
// Journal sources remap these namespaces and supply their own wide string.
#pragma push_macro("std")
#pragma push_macro("ECBase")
#pragma push_macro("ECString")
#undef std
#undef ECBase
#undef ECString
namespace ECBase { class ECString; }
namespace PlotDestinationTypes {
    using std::wstring;
    using ECBase::ECString;
}
#pragma pop_macro("ECString")
#pragma pop_macro("ECBase")
#pragma pop_macro("std")
#else
#define DAO_EXTERNAL_WSTRING_OPERATIONS
#define DAO_WSTRING_CONCAT_OPERATIONS
#include "ECBase/ECString.h"
#undef DAO_WSTRING_CONCAT_OPERATIONS
#undef DAO_EXTERNAL_WSTRING_OPERATIONS
#endif
#include <windows.h>
#include <new>

namespace std {
#ifdef std
using PlotDestinationTypes::wstring;
template<class T> struct vector
#else
template<> class vector<ECBase::ECString, allocator<ECBase::ECString> >
#endif
{
public:
    vector(unsigned int count);
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    __forceinline ECDynArray(unsigned int count) : std::vector<T>(count) {}
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    void* operator=(void* other);
};
}

namespace std {
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x45 - 12];
    char isNil;
};

#ifdef std
template<class K, class V> struct pair
#else
template<> struct pair<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >
#endif
{
#ifdef std
    pair(K* first, V* second);
#else
    pair(ECBase::ECString* first, ECBase::ECDynArray<ECBase::ECString>* second);
#endif
    ~pair();
    int pad[11];
};

template<class K, class V> struct map {
    map() {
        head = (TreeNode*)_Buynode();
        ((unsigned char*)head)[0x39] = 1;
        *(void**)((char*)head + 4) = head;
        *(void**)head = head;
        *(void**)((char*)head + 8) = head;
        size = 0;
    }
    map(const map& other);
    static void* _Buynode();
    int unk0;
    TreeNode* head;
    unsigned size;
    struct iterator {
        map* tree;
        TreeNode* node;
    };
    iterator begin() {
        iterator it;
        it.tree = this;
        it.node = head->left;
        return it;
    }
    iterator end() {
        iterator it;
        it.tree = this;
        it.node = head;
        return it;
    }
    iterator erase(iterator first, iterator last);
    ~map() {
        erase(begin(), end());
        ::operator delete(head);
        head = 0;
        size = 0;
    }
};
}

class PlotDestinationMap {
public:
    void* FUN_006F5EA0(void* out, void* p);
    bool Insert(void* tag, void* plots);
    PlotDestinationMap(std::vector<std::wstring> v0);
    ~PlotDestinationMap();
    PlotDestinationMap(const PlotDestinationMap& source);

#ifdef std
#pragma push_macro("ECString")
#undef ECString
    typedef PlotDestinationTypes::ECString Key;
#pragma pop_macro("ECString")
#else
    typedef ECBase::ECString Key;
#endif
    std::map<Key, ECBase::ECDynArray<Key> > map;
    std::wstring defaultKey;  // +0x0C
    ECBase::ECDynArray<Key> defaultValue;  // +0x28
};
