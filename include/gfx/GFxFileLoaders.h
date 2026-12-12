#pragma once

#include "GRefCount.h"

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

// StyleSheet.load(): reads the file on the loading thread (Load), then parses it
// into the style sheet on the movie's thread (Init).
class GFxASCSSFileLoader : public GRefCountBase<GFxASCSSFileLoader>
{
  public:
    GFxASCSSFileLoader()
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    virtual ~GFxASCSSFileLoader()
    {
    }
    virtual void Load(const char *filename, GFxFileOpener *pfo) = 0;
    virtual void Init(GASEnvironment *penv, GASObject *ptarget) = 0;
};
