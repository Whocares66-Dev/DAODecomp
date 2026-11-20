#include <hash_map>
#include <string>
typedef stdext::hash_map<std::wstring, int> Map;
typedef Map::_Mybase Hash;
typedef Map::iterator Iterator;
typedef std::pair<Iterator, bool> Result;
template<> Hash::iterator Hash::erase(Hash::iterator);
// Erases an active iterator and returns the successor with an end-validity flag.
// FUNCTION: 0x004C6410
Result* __fastcall FUN_004C6410(Map* map, void*, Result* __restrict out, Result* __restrict where)
{
    bool valid = where->second;
    out->Result::pair();
    if (valid) {
        where->second = false;
        out->first = map->erase(where->first);
        if (out->first != map->end())
            out->second = true;
    }
    return out;
}
