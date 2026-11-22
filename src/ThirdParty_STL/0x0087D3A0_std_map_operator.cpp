#include <map>
#include <list>
#include "InputMapper/KeyWord.h"
namespace InputMapper {
struct Entry;
__forceinline bool operator<(const KeyWord& left, const KeyWord& right)
{
    return static_cast<unsigned char>(left.operator<(&right.word)) != 0;
}
}
namespace Core { template<class T> struct ListQueue { std::list<InputMapper::Entry*> list0; int d; ListQueue(int = 0); ListQueue(const ListQueue&); }; }
// FUNCTION: 0x0087D3A0 std::map<InputMapper::KeyWord,Core::ListQueue<InputMapper::Entry*> >::operator[]
template class std::map<InputMapper::KeyWord, Core::ListQueue<InputMapper::Entry*> >;
