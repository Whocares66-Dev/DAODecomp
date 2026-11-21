#pragma once
#include <windows.h>
#include <new>

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};

template<class T> struct vector {
    vector(unsigned int count);
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

namespace ECBase {
struct ECString : std::wstring {};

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

template<class K, class V> struct pair {
    pair(K* first, V* second);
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

    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > map;
    std::wstring defaultKey;  // +0x0C
    ECBase::ECDynArray<ECBase::ECString> defaultValue;  // +0x28
};
