#pragma once
#include "GFxState.h"

#include <new>

class GFile;
class GFxStream;

// Abstract in the game: its constructor (inline in every user) stores no
// vftable.
class __declspec(novtable) GFxZlibSupportBase : public GFxState
{
  public:
    GFxZlibSupportBase() : GFxState(State_ZlibSupport)
    {
    }
    virtual GFile *CreateZlibFile(GFile *in) = 0;
};
class GFxZlibSupport : public GFxZlibSupportBase
{
  public:
    virtual GFile *CreateZlibFile(GFile *in);
    virtual void InflateWrapper(GFxStream *pin, unsigned char *pbuffer, unsigned bufferSize);
};
