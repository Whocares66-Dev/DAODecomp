#pragma once
#include "AtmosphereSky.h"

// The sky parameters (AtmosphereSky, which SetDefaults 0x0055C910 / Recompute 0x0055BFA0 work on) plus the owner.
class AtmosphereConstants : public AtmosphereSky
{
  public:
    AtmosphereConstants(void *owner);
    AtmosphereConstants &operator=(const AtmosphereConstants &source);
    void *owner;
};
