// Candidate for 0x004DF870 GdaStore::DeleteNamedTables.

void __cdecl _invalid_parameter_noinfo();

#include "C2DASource.h"

struct TreeNode {
    TreeNode* left;     // +0
    TreeNode* parent;   // +4
    TreeNode* right;    // +8
    unsigned int key;   // +0xc
    C2DASource* value;  // +0x10
    char color;
    char isNil;
};

namespace std {
template<class K, class V>
class _Tree {
public:
    class const_iterator {
    public:
        _Tree* _Mycont;
        TreeNode* _Ptr;
        const_iterator() : _Mycont(0), _Ptr(0) {}
        const_iterator(TreeNode* p, _Tree* c) { _Ptr = p; _Mycont = c; }
        void _Inc();
        void operator++() { _Inc(); }
        TreeNode* operator->() const
        {
            if (_Mycont == 0)
                _invalid_parameter_noinfo();
            if (_Ptr == _Mycont->head)
                _invalid_parameter_noinfo();
            return _Ptr;
        }
        bool operator==(const const_iterator& r) const
        {
            if (_Mycont == 0 || _Mycont != r._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == r._Ptr;
        }
    };
    void* unk0;          // +0
    TreeNode* head;      // +4
    unsigned int size;   // +8
    const_iterator begin() { return const_iterator(head->left, this); }
    const_iterator end() { return const_iterator(head, this); }
    void _Erase(TreeNode* node);
    void clear()
    {
        _Erase(head->parent);
        head->parent = head;
        size = 0;
        head->left = head;
        head->right = head;
    }
};
}

typedef std::_Tree<unsigned int, C2DASource*> EnvTree;

struct EnvLoop {
    EnvTree::const_iterator it;
    bool keep;
};

class GdaStore {
public:
    EnvTree environmentTables;   // +0
    int unkC;
    C2DASource* unk10;
    int DeleteNamedTables();
};

// FUNCTION: 0x004DF870
int GdaStore::DeleteNamedTables()
{
    EnvLoop l;
    if (environmentTables.size != 0) {
        EnvLoop cur = { environmentTables.begin(), true };
        bool keep = true;
        l.it = cur.it;
        l.keep = keep;
        for (; keep; keep = (volatile bool&)l.keep) {
            C2DASource*& r = keep ? cur.it->value : unk10;
            C2DASource* t = r;
            if (t != 0) {
                t->Reset();
                delete t;
            }
            if (!keep)
                break;
            ++l.it;
            cur.it._Mycont = (EnvTree* volatile&)l.it._Mycont;
            TreeNode* endNode = environmentTables.head;
            if (cur.it._Mycont == 0 || cur.it._Mycont != &environmentTables)
                _invalid_parameter_noinfo();
            cur.it._Ptr = (TreeNode* volatile&)l.it._Ptr;
            if (cur.it._Ptr == endNode) break;
        }
    }
    environmentTables.clear();
    return 1;
}
