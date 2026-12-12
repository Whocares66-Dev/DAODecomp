#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class Resources;
class ScriptCache
{
  public:
    ECBase::ECDynArray<Resources> preloaded; // +0x0 (push_back 0x005ABD70 is std::vector<Resources>'s)
    ECBase::ECString extension;              // +0x10
    ScriptCache(const ECBase::ECString &compiledExtension);
    void Preload(ECBase::ECString *name);
    ~ScriptCache();
};
