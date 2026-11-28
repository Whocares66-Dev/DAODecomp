#include "ECBase/ECHashParams.h"
#include <string>
#include <hash_map>
#include <utility>
namespace ECBase
{
template <class K, class V, class P> struct ECHashMap : stdext::hash_map<K, V>
{
    typedef stdext::hash_map<K, V> Base;
    typedef std::pair<typename Base::iterator, bool> Cursor;
    void Previous(Cursor *input);
};
// Moves a valid cursor backward, invalidating it at the first element.
// ECHashMap and cursor layout are established by the adjacent 0x004D0B30.
// FUNCTION: 0x004D0AD0 ECBase::ECHashMap::Previous
template <class K, class V, class P> void ECHashMap<K, V, P>::Previous(Cursor *input)
{
    if (input->second)
    {
        if (input->first == Base::begin())
        {
            input->second = false;
            return;
        }
        --input->first;
    }
}
template void ECHashMap<std::wstring *, int, ECHashParams<std::wstring *> >::Previous(Cursor *);
} // namespace ECBase
