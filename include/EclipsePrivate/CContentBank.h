#pragma once

namespace std {
struct wstring { int pad[7]; wstring(); ~wstring(); };
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x15 - 12];
    bool isNil;

};
}

namespace std {

template<class T> struct _Tree {
    int unk0;
    TreeNode* head;
    int unk8;
    int unkC;
    unsigned int size;
    _Tree() { head = _Buynode(); head->isNil = true; head->parent = head; head->left = head; head->right = head; unk8 = 0; size = 0; } TreeNode* _Buynode();
    void _Erase(void* node);
    struct iterator {
        const void* cont;
        TreeNode* ptr;
        iterator(TreeNode* p, const void* c) : cont(c), ptr(p) {}
    };
    iterator erase(iterator first, iterator last);
    __forceinline iterator begin() { return iterator(head->left, this); }
    __forceinline iterator end() { return iterator(head, this); }
    __forceinline ~_Tree() {
        head->parent = head;
        unk8 = 0;
        head->left = head;
        head->right = head;
        erase(begin(), end());
        delete head;
        head = 0;
        unk8 = 0;
    }
};
}

namespace std {

template<class K, class V> struct map {
    int unk0;
    std::TreeNode* head;
    int unk8;
    int unkC;
    unsigned int size;
    map() { head = _Buynode(); head->isNil = true; head->parent = head; head->left = head; head->right = head; unk8 = 0; size = 0; }
    TreeNode* _Buynode();
    struct iterator {
        const void* cont;
        std::TreeNode* ptr;
        iterator(std::TreeNode* p, const void* c) : cont(c), ptr(p) {}
    };
    iterator erase(iterator first, iterator last);
    __forceinline ~map() {
        erase(iterator(head->left,this),iterator(head,this));
        delete head;
        head = 0;
        unk8 = 0;
    }
};
}

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();  // slot 0, 0x005BE170
    virtual bool Load();  /* new slot 1, not yet matched, named after EclipsePrivate::CContentBank_FMOD::Load */
    virtual bool PrecacheGroup(void* param_1, bool param_2);  /* new slot 2, not yet matched, named after EclipsePrivate::CContentBank_FMOD::PrecacheGroup */
    virtual bool Precache(void*);  /* new slot 3, not yet matched, named after EclipsePrivate::CContentBank_FMOD::Precache */
    virtual unsigned int GetMemoryUsedKB();  /* new slot 4, not yet matched, named after EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB */
    virtual bool GetGroupProperty(void*, void*, void*);  /* new slot 5, not yet matched, named after EclipsePrivate::CContentBank_FMOD::GetGroupProperty */

    CContentBank();
    std::wstring name;  // +0x4 own, 2 files [type?]
    int unk20;  // +0x20 own, 2 files
    std::map<int, void*> tree1;  // +0x24 own, 1 files [width from tsv]; also: std::_Tree tree1 (own, 1 files)
    std::_Tree<int> tree2;  // +0x38 own, 1 files [width from tsv]; also: std::_Tree tree2 (own, 1 files)
    int unk4C;
};
}




