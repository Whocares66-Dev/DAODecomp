#pragma once
// The style sheet loading task of the movie root's load queue (StyleSheet.load).
#include "gfx/GFxTaskManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxString.h"

class GFxLoadStates;

class GFxLoadCSSTask : public GFxTask
{
  public:
    GFxLoadCSSTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                   GFxLoadQueueEntry::LoadHolder<GFxASCSSFileLoader> cssHolder); // 0x0094F900

    virtual void Execute(); // 0x009524F0

    bool IsDone() const; // 0x0094FA40 (the same code as GFxLoadXMLTask::IsDone)

  private:
    // Layout from the constructor 0x0094F900 (0x2C bytes; the destructor is the XML task's, 0x0094F9B0).
    GPtr<GFxLoadStates> pLoadStates;     // +0x18
    GFxString Level0Path;                // +0x1C
    GFxString Url;                       // +0x20
    GPtr<GFxASCSSFileLoader> pCSSLoader; // +0x24
    volatile UInt32 Done;                // +0x28
};
