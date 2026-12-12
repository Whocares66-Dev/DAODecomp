#pragma once
#include "Core/ListQueue.h"

class AbilityInstance;

class Destroyer
{
  public:
    struct DestroyerHelperBase
    {
      public:
        virtual void Destroy() = 0;
    };

    template <class T> struct DestroyerHelper;

    void AddAbilityInstance(AbilityInstance *instance); // 0x0062CF10

    Core::ListQueue<DestroyerHelperBase *> helpers;
};
