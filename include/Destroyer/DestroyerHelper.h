#pragma once
#include "Destroyer.h"

template <class T> struct Destroyer::DestroyerHelper : public Destroyer::DestroyerHelperBase
{
  public:
    DestroyerHelper(T *value) : instance(value)
    {
    }
    virtual void Destroy()
    {
        delete instance;
    }
    T *instance;
};
