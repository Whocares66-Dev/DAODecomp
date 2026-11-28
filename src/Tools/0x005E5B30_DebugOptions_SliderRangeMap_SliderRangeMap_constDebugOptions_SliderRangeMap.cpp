// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ
// (all 105 bytes match). Only remaining issue is a reference-name complaint:
// the EH cleanup's call to the std::map base destructor at 0x005E59e0 is
// reported as 'std::map<>::~map' from my file, while the library names it
// std::_Tree<?>::~_Tree. Stand-in uses namespace std { template<K,V> struct
// _Tree { int pad[3]; ~_Tree(); }; template<K,V> struct map : _Tree<K,V> {
// map(const map&); }; struct wstring { int pad[7]; wstring(const wstring&);
// ~wstring(); }; }. Tried a user ~map() too: same complaint. Suspect the
// checker derives the name from the derived map class; a fix needs a different
// base shape. wstring must be 0x1c bytes (pad[7]) so ints land at +0x28/+0x2c.
// Candidate for 0x005E5B30 DebugOptions::SliderRangeMap::SliderRangeMap(const
// DebugOptions::SliderRangeMap&).

namespace std
{
template <class K, class V> struct _Tree
{
    int pad[3];
    ~_Tree();
};
template <class K, class V> struct map : public _Tree<K, V>
{
    map(const map &other);
    ~map()
    {
    }
};
struct wstring
{
    int pad[7];
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std

namespace DebugOptions
{
class SliderRangeMap : public std::map<int, int>
{
  public:
    SliderRangeMap(const SliderRangeMap &other);
    std::wstring name;
    int unk28;
    int unk2C;
};
} // namespace DebugOptions

// FUNCTION: 0x005E5B30
DebugOptions::SliderRangeMap::SliderRangeMap(const DebugOptions::SliderRangeMap &other)
    : std::map<int, int>(other), name(other.name)
{
    unk28 = other.unk28;
    unk2C = other.unk2C;
}
