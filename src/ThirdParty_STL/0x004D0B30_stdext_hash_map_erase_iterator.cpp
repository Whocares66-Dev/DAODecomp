#include "ECBase/ECHashParams.h"
#include <string>
#include <hash_map>
#include <utility>
typedef std::wstring *Key;
typedef stdext::hash_map<Key, int> Map;
typedef Map::_Mybase Hash;
typedef std::pair<Map::iterator, bool> Result;
template <> Hash::iterator Hash::erase(Hash::iterator);
namespace ECBase
{
template <class K, class V, class P> struct ECHashMap : stdext::hash_map<K, V>
{
    typedef stdext::hash_map<K, V> Base;
    typedef std::pair<typename Base::iterator, bool> Cursor;
    Cursor erase(Cursor *input);
};
// Engine iterator wrapper: the cursor pairs a checked STL iterator with
// validity. ECHashMap inheritance is also established by 0x00413100; the packet
// STL name cannot express this overload, which takes a cursor pointer and
// returns a cursor.
// FUNCTION: 0x004D0B30 ECBase::ECHashMap::erase
template <class K, class V, class P> typename ECHashMap<K, V, P>::Cursor ECHashMap<K, V, P>::erase(Cursor *input)
{
    Cursor out;
    if (input->second)
    {
        input->second = false;
        out.first = Base::erase(input->first);
        if (out.first != Base::end())
            out.second = true;
    }
    return out;
}
template Result ECHashMap<Key, int, ECHashParams<Key> >::erase(Result *);
} // namespace ECBase
