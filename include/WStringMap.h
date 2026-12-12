#pragma once

// The engine's string-keyed map, the address library's WStringMap<T>: a
// std::map<ECString, T> at +0, a key string at +0xC and the default value at
// +0x28 (0x2C bytes for a pointer or byte value; 0xB0 for InputModeGroup).
// - constructor (0x005B8710 and 0x004F6EB0 for two pointer instantiations,
// 0x0088F9A0 for <unsigned char>, 0x00890E50 for
//   <InputModeGroup>): the tree's head node, the string, then the default from
//   the argument;
// - copy constructor (0x0088F930 for <unsigned char>): the map, the string, the
// default;
// - destructor (0x005B8790 and 0x00461370 for pointer values, 0x00890F00 for
// <InputModeGroup>): the string first,
//   then the tree;
// - GetOrDefault (0x006003E0, unnamed upstream; INFERRED name): find(key), the
// node's value or the default;
// - Insert (0x0088F5A0 for <unsigned char>, the library's
// InputModeGroup::TextSet::Insert; 0x00890930 for
//   <InputModeGroup>): insert(value_type(key, value)).second.
// Callers walk it with Begin/Value/Next (the library's
// WStringMap<?>::GetFoundValue 0x005B78D0 is Value out of line). All are
// declared here and defined, per instantiation, in the file the exe places them
// in.

#include <map>
#include "ECBase/ECString.h"

template <class T> class WStringMap
{
  public:
    typedef std::map<ECBase::ECString, T> Map;
    explicit WStringMap(T defaultValue);
    WStringMap(const WStringMap &other);
    ~WStringMap();
    // Inline, with the self check around the whole copy
    // (InputModeGroup::operator= 0x0088FA20).
    __forceinline WStringMap &operator=(const WStringMap &other)
    {
        if (this != &other)
        {
            map = other.map;
            name = other.name;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
    T &GetOrDefault(const ECBase::ECString &key);
    // operator[] (0x0059D180 for <Gff4::FlatRef>, ret 4): std::map::operator[]
    // with the default value; GraphicsStructures::XMLToGff4Converter::ReadXMLExport
    // 0x005A2580 stores through the returned address.
    T &operator[](const ECBase::ECString &key);
    bool Insert(const ECBase::ECString &key, const T &value);
    // Find (0x00A5E9F0, ret 8; the library's std::map<std::wstring,?>::find): the
    // result is cleared, the tree's find (std::map::find 0x00512A10) runs, and
    // when it is not end() found is set and the iterator stored.
    struct FindResult
    {
        typename Map::iterator it;
        bool found;

        __forceinline FindResult()
        {
        }
        __forceinline FindResult(const typename Map::iterator &position, bool succeeded)
            : it(position), found(succeeded)
        {
        }
    };
    void EraseSharedTreeClipCache(FindResult *result); // 0x00A61FC0 for the animation tree cache
    // Erase (0x005B8160 for SoundManager's max-playback groups, ret 4): when the
    // result was found, the tree's erase (0x005B7C50) and found cleared. Defined
    // below, visible to its callers like Find: ~SoundEventInstance 0x005BA350 then
    // keeps the found iterator's words in registers though it passes the result here.
    void Erase(FindResult *result);
    void EraseAndDelete(const ECBase::ECString &key);
    FindResult Find(const ECBase::ECString &key);
    // GetFoundValue (0x005B78D0, ret 4): the found entry's value (node +0x28,
    // through the checked iterator), else the default; a reference (its callers
    // read through the returned address: CContent_FMOD::ApplyVolumeAndPitch
    // 0x005C3D10).
    T &GetFoundValue(const FindResult &result);
    // FindValue (0x005B8060, ret 4; INFERRED name upstream): Find, then the found
    // value or 0. For pointer values.
    T FindValue(const ECBase::ECString &key);
    // Contains (0x00569F00, ret 4; INFERRED name upstream): the tree's find
    // (0x00512A10) != end().
    bool Contains(const ECBase::ECString &key);
    // ClearAndDeleteValues (0x005B7BC0; 0x005B8120 and 0x005B8330 are jmp thunks
    // to it): deletes every value through its virtual destructor (`push 1; call
    // [vftable]`), walking a checked const_iterator, then the tree's clear()
    // (_Erase of the root, head relinked, size 0). For pointer values;
    // ~SoundProjectMap 0x005B8B50 calls it.
    void ClearAndDeleteValues();
    struct Iterator
    {
        typename Map::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator &i)
    {
        if (map.size() != 0)
        {
            i.it = map.begin();
            i.valid = true;
        }
        else
        {
            i.valid = false;
        }
    }
    __forceinline const T &Value(const Iterator &i) const
    {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator &i)
    {
        if (i.valid)
        {
            ++i.it;
            if (i.it == map.end())
                i.valid = false;
        }
    }
    Map map;               // +0x00
    ECBase::ECString name; // +0x0C
    T defaultValue;        // +0x28

  protected:
    WStringMap();
};

// The image-text lookup copies the node before the checked iterator's owner.
template <> struct WStringMap<ECBase::ECString>::FindResult
{
    typedef WStringMap<ECBase::ECString>::Map::iterator MapIterator;

    class ImageTextLookupIterator : public MapIterator
    {
      public:
        __forceinline ImageTextLookupIterator()
        {
        }

        __forceinline ImageTextLookupIterator(const MapIterator &other) : MapIterator(other)
        {
        }

        __forceinline ImageTextLookupIterator(const ImageTextLookupIterator &other)
        {
            this->_Ptr = other._Mynode();
            std::_Iterator_base_secure::operator=(other);
        }

        using MapIterator::operator=;
    };

    ImageTextLookupIterator it;
    bool found;

    __forceinline FindResult()
    {
    }

    __forceinline FindResult(const ImageTextLookupIterator &position, bool succeeded) : it(position), found(succeeded)
    {
    }
};

// The unsigned-keyed form (formerly UIntMap here) is the engine Map<unsigned
// int, T>: Map.h.

// Find's body is here, visible to every caller, though it is not inline (each
// instantiation is one out-of-line copy, 0x00A5E9F0 for pointer values,
// 0x0080E910 for SynchSafePointer values). The visible body is what the
// callers' code depends on: VC8 then knows the result slot does not escape, so
// a caller loads the iterator's two words when it first needs them and keeps
// them in callee-saved registers across the checked iterator's
// _invalid_parameter_noinfo calls (FindValue 0x005B8060). Declared only, the
// slot is treated as escaped and the words are re-read after every call.
template <class T> WStringMap<T>::WStringMap(T defaultValue)
{
    this->defaultValue = defaultValue;
}

template <class T> WStringMap<T>::~WStringMap()
{
}

template <class T> T &WStringMap<T>::GetOrDefault(const ECBase::ECString &key)
{
    typename Map::const_iterator found = map.find(key);
    return found != map.end() ? const_cast<T &>(found->second) : defaultValue;
}

template <class T> bool WStringMap<T>::Insert(const ECBase::ECString &key, const T &value)
{
    return map.insert(typename Map::value_type(key, value)).second;
}

template <class T> typename WStringMap<T>::FindResult WStringMap<T>::Find(const ECBase::ECString &key)
{
    FindResult r;
    r.found = false;
    typename Map::iterator it = map.find(key);
    if (it != map.end())
    {
        r.found = true;
        r.it = it;
    }
    return r;
}

template <class T> T WStringMap<T>::FindValue(const ECBase::ECString &key)
{
    FindResult r = Find(key);
    if (!r.found)
    {
        return 0;
    }
    return r.it->second;
}

template <class T> void WStringMap<T>::Erase(FindResult *result)
{
    if (result->found)
    {
        map.erase(result->it);
        result->found = false;
    }
}

template <class T> void WStringMap<T>::EraseAndDelete(const ECBase::ECString &key)
{
    typename Map::iterator it;
    it = map.find(key);
    if (it != map.end())
    {
        delete it->second;
        map.erase(it);
    }
}

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}

template <class T> void WStringMap<T>::ClearAndDeleteValues()
{
    for (typename Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}
