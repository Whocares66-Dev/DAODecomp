// Candidate for 0x004DF870 GdaStore::DeleteNamedTables.

#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

#include "C2DASource.h"

typedef std::map<unsigned int, C2DASource*> EnvTree;

// Keep the out-of-line erase used by this translation unit.
template<> void EnvTree::_Mybase::_Erase(_Nodeptr);

struct EnvLoop {
    struct Iterator : EnvTree::const_iterator {
        using EnvTree::const_iterator::_Ptr;
        Iterator() {}
        template<class Node>
        Iterator(Node p, const EnvTree* c) : EnvTree::const_iterator(p, c) {}
        void ReloadNode(const Iterator& r) { _Ptr = static_cast<const volatile Iterator&>(r)._Ptr; }
    };
    Iterator it;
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
    if (environmentTables.size() != 0) {
        EnvLoop cur = { EnvLoop::Iterator(environmentTables.begin()._Mynode(), &environmentTables), true };
        bool keep = true;
        l.it = cur.it;
        l.keep = keep;
        for (; keep; keep = (volatile bool&)l.keep) {
            C2DASource* const& r = keep ? cur.it->second : unk10;
            C2DASource* t = r;
            if (t != 0) {
                t->Reset();
                delete t;
            }
            if (!keep)
                break;
            ++l.it;
            cur.it._Mycont = (const std::_Container_base* volatile&)l.it._Mycont;
            EnvTree::const_iterator end = environmentTables.end();
            if (cur.it._Mycont == 0 || cur.it._Mycont != &environmentTables)
                _invalid_parameter_noinfo();
            cur.it.ReloadNode(l.it);
            if (cur.it._Mynode() == end._Mynode()) break;
        }
    }
    environmentTables.clear();
    return 1;
}
