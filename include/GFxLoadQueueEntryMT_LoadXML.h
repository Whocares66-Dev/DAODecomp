#pragma once
#include "GFxLoadQueueEntryMT_LoadVars.h"

class GFxLoadQueueEntryMT_LoadXML : public GFxLoadQueueEntryMT
{
  public:
    GFxLoadQueueEntryMT_LoadXML(LoadRequest *, GFxMovieRoot *) throw();
    virtual ~GFxLoadQueueEntryMT_LoadXML() throw();
    virtual bool Run();
    GFxLoadQueueEntryMT_LoadXML *vfunction1(unsigned char flags);
    Ptr<GFxLoadXMLTask> task;
    Ptr<GFxLoadStates> states;
};
