#pragma once

// The engine's string-keyed map, the address library's WStringMap<T>: a std::map<ECString, T> at +0, a key string at
// +0xC and the default value at +0x28 (0x2C bytes for a pointer or byte value; 0xB0 for InputModeGroup).
// - constructor (0x005B8710 and 0x004F6EB0 for two pointer instantiations, 0x0088F9A0 for <unsigned char>, 0x00890E50 for
//   <InputModeGroup>): the tree's head node, the string, then the default from the argument;
// - copy constructor (0x0088F930 for <unsigned char>): the map, the string, the default;
// - destructor (0x005B8790 and 0x00461370 for pointer values, 0x00890F00 for <InputModeGroup>): the string first,
//   then the tree;
// - GetOrDefault (0x006003E0, unnamed upstream; INFERRED name): find(key), the node's value or the default;
// - Insert (0x0088F5A0 for <unsigned char>, the library's InputModeGroup::TextSet::Insert; 0x00890930 for
//   <InputModeGroup>): insert(value_type(key, value)).second.
// Callers walk it with Begin/Value/Next (the library's WStringMap<?>::GetFoundValue 0x005B78D0 is Value out of line).
// All are declared here and defined, per instantiation, in the file the exe places them in.

#include <map>
#include "ECBase/ECString.h"

template<class T>
class WStringMap {
public:
    typedef std::map<ECBase::ECString, T> Map;
    explicit WStringMap(T defaultValue);
    WStringMap(const WStringMap& other);
    ~WStringMap();
    // Inline, with the self check around the whole copy (InputModeGroup::operator= 0x0088FA20).
    __forceinline WStringMap& operator=(const WStringMap& other) {
        if (this != &other) {
            map = other.map;
            name = other.name;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
    T& GetOrDefault(const ECBase::ECString& key);
    bool Insert(const ECBase::ECString& key, const T& value);
    struct Iterator {
        typename Map::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) {
        if (map.size() != 0) {
            i.it = map.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    __forceinline const T& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) {
        if (i.valid) {
            ++i.it;
            if (i.it == map.end()) i.valid = false;
        }
    }
    Map map;               // +0x00
    ECBase::ECString name; // +0x0C
    T defaultValue;        // +0x28
};

// The same shape keyed by an unsigned integer (0x14 bytes for a bool value): a std::map<unsigned, T> at +0, a key at
// +0xC and the default value at +0x10. Name INFERRED (no function of its own: its members are all inline in the exe,
// e.g. InputModeGroup's constructor 0x0088FBF0 and copy constructor 0x0088FB30).
template<class T>
class UIntMap {
public:
    typedef std::map<unsigned int, T> Map;
    __forceinline UIntMap() : defaultValue() {}
    __forceinline UIntMap& operator=(const UIntMap& other) {
        if (this != &other) {
            map = other.map;
            key = other.key;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
    Map map;               // +0x00
    unsigned int key;      // +0x0C
    T defaultValue;        // +0x10
};
