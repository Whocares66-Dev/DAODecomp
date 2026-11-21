#include <map>
#include <list>
class InputMapper { public: struct Entry; struct KeyWord { unsigned word, state; bool operator<(const KeyWord&) const; }; };
namespace Core { template<class T> struct ListQueue { std::list<InputMapper::Entry*> list0; int d; ListQueue(int = 0); ListQueue(const ListQueue&); }; }
// FUNCTION: 0x0087D3A0 std::map<InputMapper::KeyWord,Core::ListQueue<InputMapper::Entry*> >::operator[]
template class std::map<InputMapper::KeyWord, Core::ListQueue<InputMapper::Entry*> >;
