#pragma once
#include "DefaultSet.h"

template <class T, class Pr> DefaultSet<T, Pr>::~DefaultSet()
{
    delete defaultValue;
}
