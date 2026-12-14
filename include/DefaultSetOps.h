#pragma once
#include "DefaultSet.h"
#include <algorithm>

template <class T, class Pr> DefaultSet<T, Pr>::~DefaultSet()
{
    delete defaultValue;
}

template <class T, class Pr> bool DefaultSet<T, Pr>::Contains(const T *key)
{
    return set.find(*key) != set.end();
}

template <class T, class Pr> typename DefaultSet<T, Pr>::Iterator DefaultSet<T, Pr>::Find(const T &key)
{
    Iterator result;
    result.first = set.find(key);
    if (result.first != set.end())
        result.second = true;
    return result;
}

template <class T, class Pr> typename DefaultSet<T, Pr>::Iterator DefaultSet<T, Pr>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        typename Set::iterator position;
        static_cast<typename Set::const_iterator &>(position) = it.first;
        next.first = set.erase(position);
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

// A while loop, as Map::DeleteValues: the exe calls the tree's _Erase from clear() (0x00512000).
template <class T, class Pr> void DefaultSet<T, Pr>::DeleteAll()
{
    typename Set::const_iterator it = set.begin();
    while (it != set.end())
    {
        delete *it;
        ++it;
    }
    set.clear();
}

template <class T, class Pr>
template <class Predicate>
typename DefaultSet<T, Pr>::Iterator DefaultSet<T, Pr>::Find(Predicate predicate)
{
    Iterator found;
    found.first = std::find_if(set.begin(), set.end(), predicate);
    if (found.first != set.end())
        found.second = true;
    return found;
}
