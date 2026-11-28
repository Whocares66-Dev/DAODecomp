namespace std
{
template <class T> class vector
{
  public:
    int pad[4];
    vector(const vector &other);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    bool empty();
    void push_back(const T &value);
};
class wstring
{
  public:
    int pad[7];
    wstring();
    wstring(const wchar_t *text);
    wstring(const char *text);
    wstring(const wstring &other);
    ~wstring();
};
} // namespace std

struct MapObject;
extern std::wstring g_emptyString;

namespace ECBase
{
class ECString
{
  public:
    bool operator==(const ECString &other);
};
template <class T> class ECList
{
  public:
    void *GetNext_0xC(void *iterator);
};
} // namespace ECBase

struct NameListIter
{
    void *first;
    void *second;
};

namespace std
{
template <class A, class B> struct pair
{
    pair();
    A first;
    B second;
};
} // namespace std

namespace ECResMan
{
class NameList : public ECBase::ECList<std::wstring>
{
  public:
    char pad[0x28];
    NameList(std::wstring n);
    ~NameList();
    void ListFrontOrDefault(void *out);
};
class ResMan
{
  public:
    bool ListNames(void *a0, std::wstring *name, std::wstring *a2, void *a3, std::wstring *filter);
};
ResMan *__cdecl Manager();
} // namespace ECResMan

struct Resources
{
    void *resource;
    ~Resources();
    static Resources __cdecl Find(void *name, unsigned int type);
};

struct MapObject
{
    char pad[0x17c];
    MapObject(void *arg);
    void LoadFromResource(Resources *r);
};

void _invalid_parameter_noinfo();

namespace SmartData
{
struct PointerMemberLookup
{
};
struct InternalStorage
{
};
struct ObserverNotification
{
};

template <class T, class L, class S, class N> class Attribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void *value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void *name, unsigned int key);
    virtual unsigned int GetMemberId(void *name);
    virtual void *GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual void *GetText(void *out);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual void vf48();
    virtual void *GetOwner();
    virtual void RefreshData();
    virtual void SetValue(T value);
    int unk4[3];
};
} // namespace SmartData

class WorldMap
{
  public:
    int pad0[0x58 / 4];
    std::vector<MapObject *> maps;
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        primaryMap;
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        secondaryMap;
    SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        fadeMap;
    void LoadMapResources();
    void MergeLoadedMaps();
    void ResolveMapConnections();
};

extern int DAT_00af046c;
extern wchar_t *DAT_00adef14;

__forceinline void LoadAndAppend(std::vector<unsigned int> *maps, unsigned int value, Resources *res)
{
    ((MapObject *)value)->LoadFromResource(res);
    maps->push_back(value);
}

// FUNCTION: 0x00701990
void WorldMap::LoadMapResources()
{
    std::vector<MapObject *> *mapsp = &maps;
    if (mapsp->empty())
    {
        ECResMan::NameList names((std::wstring()));
        {
            std::wstring mapName(L"MAP");
            std::wstring emptyName(L"");
            ECResMan::Manager()->ListNames(&names, &emptyName, &mapName, 0, &g_emptyString);
        }
        std::pair<NameListIter, bool> pr;
        names.ListFrontOrDefault(&pr);
        if (pr.second)
        {
            void *node = pr.first.second;
            void *owner = pr.first.first;
            do
            {
                {
                    if (owner == 0)
                    {
                        _invalid_parameter_noinfo();
                    }
                    if (node == ((void **)owner)[1])
                    {
                        _invalid_parameter_noinfo();
                    }
                    Resources res = Resources::Find((char *)node + 8, DAT_00af046c);
                    if (res.resource == 0)
                    {
                        continue;
                    }
                    else
                    {
                        MapObject *m = new MapObject((char *)node + 8);
                        LoadAndAppend((std::vector<unsigned int> *)mapsp, (unsigned int)m, &res);
                        bool isFade;
                        {
                            std::wstring fadeName("fade_map.map");
                            isFade = ((ECBase::ECString *)((char *)node + 8))
                                         ->operator==((const ECBase::ECString &)fadeName);
                        }
                        if (isFade)
                        {
                            fadeMap.SetValue(m);
                        }
                        names.GetNext_0xC(&pr);
                    }
                }
                node = pr.first.second;
                owner = pr.first.first;
            } while (pr.second);
        }
    }
    MergeLoadedMaps();
    ResolveMapConnections();
}
