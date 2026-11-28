#include <Multithreading/ScopedLock.h>
#include <Graphics/IMoviePlayer.h>

struct BINK;
extern "C" __declspec(dllimport) void __stdcall BinkClose(BINK *bink);
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std
{
class wstring
{
  public:
    ~wstring();
    int pad[7];
};

template <class A, class B> struct pair
{
    A first;
    B second;

    pair() : first(), second()
    {
    }
};

struct _Container_base
{
};

struct _Iterator_base
{
    const _Container_base *owner;

    _Iterator_base() : owner(0)
    {
    }
};

template <class T> class list : public _Container_base
{
  public:
    struct node
    {
        node *next;
        node *prev;
        T value;
    };

    struct iterator : _Iterator_base
    {
        node *ptr;

        iterator() : ptr(0)
        {
        }

        iterator(node *position, const list *container) : ptr(position)
        {
            if (!container)
                _invalid_parameter_noinfo();
            owner = container;
        }

        T &operator*() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (ptr == static_cast<const list *>(owner)->head)
                _invalid_parameter_noinfo();
            return ptr->value;
        }

        T *operator->() const
        {
            return &**this;
        }

        iterator &operator++()
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (ptr == static_cast<const list *>(owner)->head)
                _invalid_parameter_noinfo();
            ptr = ptr->next;
            return *this;
        }

        bool operator==(const iterator &other) const
        {
            if (!(owner && owner == other.owner))
                _invalid_parameter_noinfo();
            return ptr == other.ptr;
        }
    };

    static __forceinline node *&_Nextnode(node *position)
    {
        return position->next;
    }

    iterator begin()
    {
        return iterator(_Nextnode(head), this);
    }
    iterator end()
    {
        return iterator(head, this);
    }
    bool empty() const
    {
        return size == 0;
    }

    __forceinline void clear()
    {
        node *next;
        node *current = head->next;
        head->next = head;
        head->prev = head;
        size = 0;
        for (; current != head; current = next)
        {
            next = current->next;
            current->value.~T();
            ::operator delete(current);
        }
    }

    int unk0;
    node *head;
    unsigned size;
};

template <class T> class vector
{
  public:
    struct iterator
    {
        vector *owner;
        T *ptr;

        iterator(T *position, vector *container)
        {
            if (!(container && container->first <= position && position <= container->last))
                _invalid_parameter_noinfo();
            owner = container;
            ptr = position;
        }
    };

    iterator begin()
    {
        return iterator(first, this);
    }
    iterator end()
    {
        return iterator(last, this);
    }

    iterator erase(iterator first, iterator last);
    void _Insert_n(iterator position, unsigned count, const T &value);

    __forceinline void assign(unsigned count, const T &value)
    {
        T copy = value;
        erase(begin(), end());
        _Insert_n(begin(), count, copy);
    }

    int unk0;
    T *first;
    T *last;
    T *capacity;
};
} // namespace std

namespace stdext
{
template <class K, class V> class hash_map
{
  public:
    typedef std::list<std::pair<const K, V> > list_type;
    typedef typename list_type::iterator iterator;

    struct _List_position
    {
        iterator pos;

        _List_position(iterator it) : pos(it.ptr, static_cast<const list_type *>(it.owner))
        {
        }
    };

    int pred;
    list_type list;
    std::vector<_List_position> buckets;
    unsigned mask;
    unsigned maxIndex;

    bool empty() const
    {
        return list.empty();
    }
    iterator begin()
    {
        return list.begin();
    }
    iterator end()
    {
        return list.end();
    }

    __forceinline void clear()
    {
        list.clear();
        buckets.assign(9, list.end());
        mask = 1;
        maxIndex = 1;
    }
};
} // namespace stdext

template <class V> class StringMap
{
  public:
    typedef stdext::hash_map<std::wstring, V> Map;
    typedef std::pair<typename Map::iterator, bool> Position;

    Map map;
    std::wstring defaultName;
    V defaultValue;

    __forceinline Position FirstPosition()
    {
        Position pos;
        if (!map.empty())
        {
            pos.first = map.begin();
            pos.second = true;
        }
        return pos;
    }

    __forceinline V &GetValueOrDefault(const Position &pos)
    {
        if (pos.second)
            return pos.first->second;
        return defaultValue;
    }

    __forceinline void Next(Position &pos)
    {
        if (pos.second)
        {
            ++pos.first;
            if (pos.first == map.end())
                pos.second = false;
        }
    }
};

namespace Renderer
{
class MoviePlayerInternal : public Graphics::IMoviePlayer
{
  public:
    virtual void ClearPreloaded();

    int field4;
    Multithreading::Mutex mutex;
    int pad28[(0x58 - 0x28) / 4];
    StringMap<BINK *> obj58;
};
} // namespace Renderer

// FUNCTION: 0x00468F20
void Renderer::MoviePlayerInternal::ClearPreloaded()
{
    Multithreading::ScopedLock lock(&mutex, true);
    StringMap<BINK *>::Position pos = obj58.FirstPosition();
    while (pos.second)
    {
        BINK *bink = obj58.GetValueOrDefault(pos);
        if (bink)
            BinkClose(bink);
        obj58.Next(pos);
    }
    obj58.map.clear();
}
