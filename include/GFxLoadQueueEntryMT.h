#pragma once
class EntryData
{
  public:
    void Cleanup();
};
#include "GNewOverrideBase.h"
struct LoadRequest;
class GFxMovieRoot;
struct Holder;
struct Data;

class GFxLoadQueueEntryMT : public GNewOverrideBase
{
  public:
    GFxLoadQueueEntryMT(LoadRequest *entry, GFxMovieRoot *movie) throw();
    virtual ~GFxLoadQueueEntryMT() throw();
    virtual bool Run() = 0;
    virtual void vf08();
    GFxLoadQueueEntryMT *vfunction1(unsigned char flags);
    int unk4;
    int unk8;
    // Preserve the raw field names used by the movie and CSS callers.
    union {
        int unkC;
        GFxMovieRoot *root;
        Holder *holder;
    };
    union {
        EntryData *unk10;
        LoadRequest *request;
        Data *data;
    };
};
