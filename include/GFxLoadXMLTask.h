#pragma once
// The XML loading task of the movie root's load queue and the loader interface it drives.
#include "gfx/GFxTaskManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxString.h"

class GFxLoadStates;
class GFxFileOpener;
class GASEnvironment;
class GASObject;

// Implemented by the XML support: loads and parses the file the task resolved.
class GFxXMLFileLoader : public GRefCountBase<GFxXMLFileLoader>
{
  public:
    virtual void Load(const char *pfilename, GFxFileOpener *pfileOpener) = 0;
    virtual void InitASXml(GASEnvironment *penv, GASObject *pxmlObj) = 0;
};

class GFxLoadXMLTask : public GFxTask
{
  public:
    GFxLoadXMLTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url,
                   GFxLoadQueueEntry::XMLHolderType xmlHolder); // 0x0094F800

    virtual void Execute(); // 0x00952420

    bool IsDone() const; // 0x0094FA40

  private:
    // Layout from the constructor 0x0094F800 and the destructor 0x0094F9B0 (0x2C bytes).
    GPtr<GFxLoadStates> pLoadStates;    // +0x18
    GFxString Level0Path;               // +0x1C
    GFxString Url;                      // +0x20
    GPtr<GRefCountBaseImpl> pXMLLoader; // +0x24, a GFxXMLFileLoader
    volatile UInt32 Done;               // +0x28
};
