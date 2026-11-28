#pragma once
#include "Multithreading/SynchSafePointer.h"

// A handle that holds its object through Multithreading::SynchSafePointer: the
// constructor (0x00812E80) is SynchSafePointer(0) on this. The exe does not
// show which object type it holds, so the base is instantiated on void.
class RefHandle : public Multithreading::SynchSafePointer<void>
{
  public:
    RefHandle();
};
