#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
namespace Multithreading
{
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
class wstring
{
  public:
    int unk0[7];
};
template <class A, class B> struct pair
{
    A first;
    B second;
    pair()
    {
    }
    pair(const A &a, const B &b) : first(a), second(b)
    {
    }
    pair(const pair &p) : first(p.first), second(p.second)
    {
    }
    pair &operator=(const pair &p)
    {
        first = p.first;
        second = p.second;
        return *this;
    }
};
template <class T> struct list
{
    struct Node
    {
        Node *next;
        Node *prev;
        T value;
    };
    int unk0;
    Node *head;
    unsigned count;
    struct iterator
    {
        const list *owner;
        Node *node;
        T &operator*() const
        {
            if (owner == 0)
                _invalid_parameter_noinfo();
            Node *p = node;
            if (p == owner->head)
                _invalid_parameter_noinfo();
            return p->value;
        }
        T *operator->() const
        {
            return &**this;
        }
        iterator &operator++()
        {
            if (owner == 0)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            node = node->next;
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(owner != 0 && owner == other.owner))
                _invalid_parameter_noinfo();
            return node == other.node;
        }
    };
    iterator begin()
    {
        iterator i = {this, head->next};
        return i;
    }
    iterator end()
    {
        iterator i = {this, head};
        return i;
    }
};
} // namespace std
namespace ECResMan
{
struct RimEntry
{
    void *source;
    int unk4;
    int state;
    int unkC;
    int unk10;
};
} // namespace ECResMan
namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    typedef std::pair<const K, V> value_type;
    typedef std::list<value_type> list_type;
    typedef typename list_type::iterator iterator;
    typedef std::pair<iterator, bool> Result;
    int unk0;
    list_type entries;
    int unk10[6];
    Result erase(Result *where);
    iterator begin()
    {
        return entries.begin();
    }
    iterator end()
    {
        return entries.end();
    }
    unsigned size() const
    {
        return entries.count;
    }
};
} // namespace stdext
namespace ECResMan
{
class RimMap
{
  public:
    typedef stdext::hash_map<std::wstring, RimEntry> Map;
    typedef Map::Result Result;
    Map map;
    std::wstring defaultName;
    RimEntry defaultValue;
    __forceinline bool GetFirst(Result &out)
    {
        if (map.size() == 0)
            return false;
        out = Result(map.begin(), true);
        return true;
    }
    __forceinline RimEntry &GetNext(Result &current, Result &old)
    {
        if (current.second)
        {
            ++current.first;
            if (current.first == map.end())
                current.second = false;
            return old.first->second;
        }
        return defaultValue;
    }
};
class ResMan
{
  public:
    void UnregisterRimsOfSource(void *source);
    int unk0[0x90 / 4];
    RimMap rimMap;
    Multithreading::Mutex rimMutex;
};
} // namespace ECResMan
// FUNCTION: 0x004C65F0
void ECResMan::ResMan::UnregisterRimsOfSource(void *source)
{
    if (rimMutex.Lock(-1) == true)
    {
        RimMap::Result current;
        if (rimMap.GetFirst(current))
        {
            do
            {
                RimMap::Result old = current;
                RimEntry *value;
                if (current.second)
                {
                    ++current.first;
                    if (current.first == rimMap.map.end())
                        current.second = false;
                    value = &old.first->second;
                }
                else
                {
                    value = &rimMap.defaultValue;
                }
                RimEntry &entry = *value;
                if (source == entry.source && entry.state != 2 && entry.state != 1)
                    rimMap.map.erase(&old);
            } while (current.second == true);
        }
        rimMutex.Unlock();
    }
}
