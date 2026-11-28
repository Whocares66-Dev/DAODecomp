// Candidate for 0x0068A5B0 NamedHashMap::NamedHashMap_copy.

namespace std
{
class wstring
{
  public:
    wstring();
    ~wstring();
};
} // namespace std

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    hash_map(void *other);
    ~hash_map();
    int pad0[10];
};
} // namespace stdext

class NamedHashMap : public stdext::hash_map<int, int>
{
  public:
    NamedHashMap(void *source);
    std::wstring name; // +0x28
};

// FUNCTION: 0x0068A5B0
NamedHashMap::NamedHashMap(void *source) : stdext::hash_map<int, int>(source)
{
}
