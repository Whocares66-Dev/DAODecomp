#include <map>
#include <string>
void __cdecl operator delete(void *) throw();
extern "C" void __cdecl _invalid_parameter_noinfo();
class Core
{
  public:
    template <class T> struct ListQueue
    {
        int unk0, unk4, count, unkC;
        ListQueue(unsigned);
        ListQueue(const ListQueue &);
    };
    template <class T> void ListRemoveValue(T *);
};
namespace std
{
template <class T> class list
{
  public:
    int unk0, unk4, count, unkC;
    ~list() throw();
};
template <class K, class V>
class map<K, V, less<K>, allocator<pair<const K, V> > >
    : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> >
{
  public:
    typedef _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > Tree;
    K defaultKey;
    V defaultValue;
    map(Core::ListQueue<unsigned>);
    V &operator[](const K &);
    typename Tree::iterator erase(typename Tree::iterator);
    struct iterator
    {
        typename Tree::iterator iter;
        bool valid;
        __forceinline iterator() : valid(false)
        {
        }
        __forceinline operator bool() const
        {
            return valid;
        }
    };
    __forceinline bool first(iterator &i)
    {
        if (empty())
        {
            i.valid = false;
            return false;
        }
        i.iter = begin();
        i.valid = true;
        return true;
    }
    __forceinline V &value(iterator i)
    {
        if (i.valid)
            return i.iter->second;
        return defaultValue;
    }
    __forceinline const K &key(const iterator &i)
    {
        if (i.valid)
            return i.iter->first;
        return defaultKey;
    }
    __forceinline void next(iterator &i)
    {
        if (i.valid)
        {
            i.iter._Inc();
            if (i.iter == end())
                i.valid = false;
        }
    }
};
template <class T> struct vector
{
    int unk0;
    T *begin;
    T *end;
    T *capacity;
    __forceinline unsigned size() const
    {
        return begin == 0 ? 0 : (unsigned)(end - begin);
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }
};
} // namespace std
namespace EC
{
namespace Cutscene
{
class Actor
{
  public:
    int pad0[9];
    bool master;
    void CollectDependencies(void *);
};
} // namespace Cutscene
} // namespace EC
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    __forceinline T &operator[](unsigned i)
    {
        if (i < size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
    void RemoveAt(unsigned);
    void InsertAt(const T &, unsigned);
};
} // namespace ECBase
class CutscenePlayer
{
  public:
    struct ActorDependencyList : public std::list<unsigned>
    {
    };
    int pad0[0x1c8 / 4];
    ECBase::ECDynArray<EC::Cutscene::Actor *> actors;
    void SortActors();
};
// FUNCTION: 0x007E2D70
void CutscenePlayer::SortActors()
{
    typedef std::map<unsigned, ActorDependencyList> Map;
    unsigned output;
    Map dependencies((Core::ListQueue<unsigned>(0)));
    unsigned i;
    for (i = 0; i < actors.size(); ++i)
    {
        EC::Cutscene::Actor *actor = actors[i];
        unsigned key = (unsigned)actor;
        actor->CollectDependencies(&dependencies[key]);
    }
    output = 0;
    while (!dependencies.empty())
    {
        Map::iterator it;
        dependencies.first(it);
        unsigned selected;
        unsigned key;
        for (;;)
        {
            if (!dependencies.value(it).count)
            {
                selected = dependencies.key(it);
                key = selected;
                break;
            }
            dependencies.next(it);
            if (!it)
                goto fallback;
        }
        if (!selected)
        {
        fallback:
            dependencies.first(it);
            selected = dependencies.key(it);
            key = selected;
        }
        EC::Cutscene::Actor *actor = (EC::Cutscene::Actor *)selected;
        actors[output++] = actor;
        if (it)
            dependencies.erase(it.iter);
        for (dependencies.first(it); it; dependencies.next(it))
            ((Core *)&dependencies.value(it))->ListRemoveValue(&key);
    }
    for (i = 0; i < actors.size(); ++i)
        if (actors[i]->master)
        {
            EC::Cutscene::Actor *actor = actors[i];
            actors.RemoveAt(i);
            actors.InsertAt(actor, 0);
            break;
        }
}
