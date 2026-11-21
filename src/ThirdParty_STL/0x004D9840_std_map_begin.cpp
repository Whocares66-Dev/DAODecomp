#include <map>
namespace Gff4 { class Block; }
template<class K, class V> class Map : public std::map<K, V> {
public:
    typedef std::map<K, V> Tree;
    struct Iterator {
        Tree* owner;
        typename Tree::_Nodeptr node;
        bool valid;
    };
    Iterator* Begin(Iterator* volatile out);
};
// Returns the first tree node with its owner and a nonempty flag.
// FUNCTION: 0x004D9840
Map<unsigned int,Gff4::Block*>::Iterator* Map<unsigned int,Gff4::Block*>::Begin(Iterator* volatile out)
{
    if (empty()) {
        Iterator* result = out;
        result->valid = false;
        return result;
    }
    Iterator* result = out;
    Tree::_Nodeptr first = _Lmost();
    result->owner = this;
    result->node = first;
    result->valid = true;
    return result;
}
