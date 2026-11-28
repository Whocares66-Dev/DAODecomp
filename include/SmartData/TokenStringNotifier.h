#pragma once

#include "SmartData/TokenStringObserver.h"

namespace SmartData
{
class Pending;

class TokenStringNotifier : public TokenStringObserver
{
  public:
    TokenStringNotifier(void *path, void *arg2, void *arg3);
    TokenStringNotifier(const TokenStringNotifier &other) : TokenStringObserver(other)
    {
        unk44 = other.unk44;
        unk48 = other.unk48;
    }
    virtual ~TokenStringNotifier();
    virtual void UpdateValue();

    Pending *unk44;
    void *unk48;
};
} // namespace SmartData
