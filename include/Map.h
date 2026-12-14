#pragma once
// The engine's ordered map, the address library's Map<K,V>: a std::map<K, V> at
// +0, a key at +0xC and the default value after it (0x14 bytes for 4-byte keys
// and values: GraphicsStructures::CrustHookMap's hooks). The same shape as
// WStringMap (WStringMap.h), keyed by any K. From the exe:
// - TryFind (0x004F2F00) and Find (0x004FF0E0, texture map) return an iterator by value
//   (ret 8: the hidden result and the key): `Iterator result; Tree::iterator
//   found = entries.find(key); if (found != entries.end()) { result.valid =
//   true; result.it = found; } return result;` (find out of line);
// - ValueOrDefault (0x0050B4D0 <unsigned int,?>): `if (i.valid) return
// i.it->second; return defaultValue;` (ret 4). Both bodies compile to the exe's
// bytes for Map<unsigned int, void*> (checked 2026-11-24, CO5); they are
// defined per instantiation in the file the exe places them in. Callers walk it
// with Begin/Value/Key/Next inline, as WStringMap's do.
#include <map>

template <class K, class V> class Map
{
  public:
    typedef std::map<K, V> Tree;
    // Constructors and assignment, all inline in the exe (no function of their
    // own; formerly declared here as UIntMap, the unsigned-keyed form):
    // InputModeGroup's constructor 0x0088FBF0 value-initialises the default and
    // leaves the key unwritten; CombatAnimPicker's constructor 0x007AAA50 zeroes
    // two registers for the std::pair<unsigned, unsigned>() argument before the
    // tree's _Buynode and stores them at +0x10/+0x14 after it (the default
    // assigned in the body); InputModeGroup::operator= 0x0088FA20 has the self
    // check around the whole copy. The default is a defaulted argument: arrays of
    // maps are built through a default constructor closure (0x0062D350, CreatureAbilities' quickbars).
    explicit Map(V value = V())
    {
        defaultValue = value;
    } // by value: Graphics::MaterialObject's two out-of-line forms (0x00501F00,
      // 0x005010F0) are ret 0x10
    Map(const Map &other) : entries(other.entries), key(other.key), defaultValue(other.defaultValue)
    {
    }
    inline Map &operator=(const Map &other)
    {
        if (this != &other)
        {
            entries = other.entries;
            key = other.key;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
    struct Iterator
    {
        typename Tree::iterator it;
        bool valid;
        Iterator() : valid(false)
        {
        }
    };
    Iterator TryFind(const K &key); // 0x004F2F00
    Iterator Find(const K &key);    // 0x004FF0E0 (the same body as TryFind)
    // GdaStore uses the unsigned-key copy at 0x004DF700. The int-key maps fold at 0x005329D0.
    bool Contains(const K &key)
    {
        return entries.find(key) != entries.end();
    }
    bool Insert(const K &key, const V &value); // 0x00533880
    V &operator[](const K &key);
    V &ValueOrDefault(const Iterator &i); // 0x0050B4D0
    // Erase (0x005B8130 <int,?>, ret 4; the library's WStringMap<?>::Erase,
    // INFERRED): when the iterator is valid, the tree's erase(iterator)
    // (0x00680220, which frees the node with no key destructor: a 4-byte key) on
    // this, then valid = false. SoundManager::PickRandomSoundSetEntry 0x005B8890
    // calls it on CContentBank::soundSets after TryFind.
    void Erase(Iterator &i);
    // 0x004DB5C0 for Gff4::Block children. Invalidates the input and returns the next position.
    Iterator EraseAndAdvance(Iterator &i);
    // find(key)'s value, or the default (0x0051F4F0 <unsigned int,void*>, which
    // the library names Core::MapFindValue<unsigned int,void*>; ret 4). Its body
    // is visible to callers: CrustHookMap::AddNode 0x00563450 keeps the hook id
    // in a register and reuses the key temporary's slot only when it is (the
    // frame is 4 bytes larger, or the id stays on the stack, when FindValue is
    // only declared).
    V &FindValue(const K &key); // 0x0051F4F0
    // 0x00519230 for owned GUI observers.
    void DeleteValues()
    {
        // a while loop: after a for loop VC8 expands one level of the tree's _Erase into this function, and
        // the exe calls it (0x007F93A0 calls 0x004D94A0)
        typename Tree::iterator it = entries.begin();
        while (it != entries.end())
        {
            delete it->second;
            ++it;
        }
        entries.clear();
    }
    void ClearMapOfOwnedVectors();                     // 0x005BDF30
    void MapEraseDeleteVector(const K &key);           // 0x00680DE0
    __declspec(noalias) V &GetOrDefault(const K &key); // 0x007B49D0
    struct ConstIterator
    {
        typename Tree::const_iterator it;
        bool valid;
    };
    Iterator Begin()
    {
        bool nonempty = entries.size() != 0;
        Iterator first;
        if (nonempty)
        {
            first.it = entries.begin();
            first.valid = true;
        }
        else
        {
            first.valid = false;
        }
        return first;
    }
    void Begin(Iterator &i)
    {
        if (entries.size() != 0)
        {
            i.it = entries.begin();
            i.valid = true;
        }
        else
        {
            i.valid = false;
        }
    }
    void Begin(ConstIterator &i) const
    {
        if (entries.size() == 0)
        {
            i.valid = false;
        }
        else
        {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    template <class Position> const V &Value(const Position &i) const
    {
        return i.valid ? i.it->second : defaultValue;
    }
    template <class Position> __forceinline const K &Key(const Position &i) const
    {
        return i.valid ? i.it->first : key;
    }
    template <class Position> void Next(Position &i) const
    {
        if (i.valid)
        {
            ++i.it;
            if (i.it == entries.end())
                i.valid = false;
        }
    }
    // the found entry's value, dereferenced inline (FindFloatParameter 0x004FF250
    // and its siblings): the checked iterator read
    V *ValuePtr(const Iterator &i)
    {
        return &i.it->second;
    }
    Tree entries;   // +0x00
    K key;          // +0x0C
    V defaultValue; // +0x10
};

// TryFind's and ValueOrDefault's bodies are visible to callers too (each still
// one out-of-line COMDAT per instantiation): a caller then keeps the key
// (passed by address) and the result's words in registers across the calls;
// declared only, they escape and are re-read (SoundManager::AddSoundSetEntries
// 0x005B8970).
template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::TryFind(const K &key)
{
    Iterator result;
    typename Tree::iterator found = entries.find(key);
    if (found != entries.end())
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

template <class K, class V> void Map<K, V>::Erase(Iterator &i)
{
    if (i.valid)
    {
        entries.erase(i.it);
        i.valid = false;
    }
}

// A while loop, as DeleteValues: the exe calls the tree's _Erase from clear() (0x005BDF30).
template <class K, class V> void Map<K, V>::ClearMapOfOwnedVectors()
{
    typename Tree::iterator it = entries.begin();
    while (it != entries.end())
    {
        delete it->second;
        ++it;
    }
    entries.clear();
}

template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::EraseAndAdvance(Iterator &current)
{
    Iterator next;
    if (current.valid)
    {
        current.valid = false;
        next.it = entries.erase(current.it);
        if (next.it != entries.end())
            next.valid = true;
    }
    return next;
}

template <class K, class V> V &Map<K, V>::ValueOrDefault(const Iterator &i)
{
    if (i.valid)
    {
        return i.it->second;
    }
    return defaultValue;
}

template <class K, class V> V &Map<K, V>::FindValue(const K &key)
{
    typename Tree::iterator f;
    f = entries.find(key);
    if (f != entries.end())
    {
        return f->second;
    }
    return defaultValue;
}

template <class K, class V> bool Map<K, V>::Insert(const K &key, const V &value)
{
    return entries.insert(std::pair<const K, V>(key, value)).second;
}

template <class K, class V> __declspec(noalias) V &Map<K, V>::GetOrDefault(const K &key)
{
    typename Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}
