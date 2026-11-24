#pragma once

#include <StdWString.h>

void __cdecl operator delete(void*);

struct Iter {
    void* cont;
    void* node;
};

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad0[9];
    unsigned char isNil;
};

// VC8 tree sentinel flags follow the key/value payload: +0x15 for integers, +0x2d for text.
template<class K> struct InputModeTreeNode : TreeNode {};
template<> struct InputModeTreeNode<ECBase::ECString> {
    InputModeTreeNode* left;
    InputModeTreeNode* parent;
    InputModeTreeNode* right;
    int pad[8];
    unsigned char color;
    unsigned char isNil;
};

namespace std {
template<class K, class V>
class _Tree {
public:
    typedef InputModeTreeNode<K> Node;
    struct Iterator { _Tree* owner; void* node; };

    __forceinline _Tree()
    {
        head = _Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }

    Node* _Buynode();
    Iterator erase(Iterator, Iterator);
    void* erase(void*, Iter, Iter);
    void* FUN_00460120(void*, Iter, Iter);

    int unk0;
    Node* head;
    unsigned size;

    ~_Tree()
    {
        void* first = *(void**)head;
        Iterator a = {this, first};
        Iterator b = {this, head};
        erase(a, b);
        void* p = head;
        operator delete(p);
        head = 0;
        size = 0;
    }
};

template<class K, class V>
class map : public _Tree<K, V> {
public:
    map() {}
    map(const map&);
    unsigned* find(unsigned*, const K*);
    void FUN_00842950(void*, unsigned*);
    void FUN_00842950(unsigned*, const K*);
    void _Copy(const map&);
};
}

class InputModeGroup {
public:
    struct Pair4 {
        std::map<unsigned int, unsigned int> m;
        int a;
        unsigned char b;

        __forceinline Pair4() : m() { b = 0; }
        Pair4(const Pair4& o) : m(o.m), a(o.a), b(o.b) {}
        ~Pair4() {}

        __forceinline Pair4& operator=(const Pair4& o)
        {
            if (this != &o) {
                unsigned ret[2];
                void* h = m.head;
                Iter first = {&m, *(void**)h};
                Iter last = {&m, h};
                m.erase(ret, first, last);
                m._Copy(o.m);
                a = o.a;
                b = o.b;
            }
            return *this;
        }
    };

#define DAO_INPUTMODEGROUP_TEXTSET_SCOPE
#include "InputModeGroup/TextSet.h"
#undef DAO_INPUTMODEGROUP_TEXTSET_SCOPE

    unsigned char unk0;       // +0x00
    unsigned char unk1;       // +0x01
    Pair4 p1;                 // +0x04
    Pair4 p2;                 // +0x18
    bool allowAllText;         // +0x2c
    TextSet unkText30;         // +0x30
    TextSet unkText5c;         // +0x5c; total size 0x88

    void SetAllowAllText(bool);
    bool AllowsInput(int*);
    int BarsInput(int*);
    int AllowsText(const ECBase::ECString&);
    int BarsText(const ECBase::ECString&);
    void AllowInput(unsigned int*);
    void BarInput(unsigned int*);
    void Allow(void*);
    void Bar(void*);
    InputModeGroup& operator=(const InputModeGroup&);
    InputModeGroup(const InputModeGroup&);
    InputModeGroup();
    ~InputModeGroup();
};
