#pragma once
// The AI event queue at AIMaster +0x64 wraps a pooled list through Container12.
#include "Container12.h"

class AIEventList : public Container12
{
  public:
    ~AIEventList();                         // Inlined into AIMaster's destructor and unwind funclets.
};
