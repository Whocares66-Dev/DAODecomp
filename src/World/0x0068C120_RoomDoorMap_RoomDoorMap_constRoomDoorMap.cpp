namespace std
{
class wstring;
template <class T> struct vector
{
    vector()
    {
    }
    vector(const vector &other);
    ~vector();
    int pad[4];
};
template <class K, class V> struct map
{
    map()
    {
    }
    map(const map &other);
    ~map();
    int pad[3];
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(const ECDynArray &other);
};
} // namespace ECBase
class RoomDoorMap
{
  public:
    RoomDoorMap(const RoomDoorMap &source);
    ~RoomDoorMap();
    std::map<unsigned long long, std::vector<unsigned int> > rooms;
    int unk0C;
    int unk10;
    ECBase::ECDynArray<std::wstring> doors;
};
// FUNCTION: 0x0068C120
RoomDoorMap::RoomDoorMap(const RoomDoorMap &source)
    : rooms(source.rooms), unk0C(source.unk0C), unk10(source.unk10), doors(source.doors)
{
}
