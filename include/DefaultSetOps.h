#pragma once
#include "DefaultSet.h"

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
