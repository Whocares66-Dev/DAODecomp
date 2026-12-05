#pragma once
#include "ECBase/ECList.h"

// A list of ids: the exe stores ECBase::ECList<unsigned short> (proxy word,
// sentinel node, size, and the default id in defaultValue at +0xC).
class CNetLayerIdQueue
{
  public:
    CNetLayerIdQueue(unsigned short tag); // 0x00A41FE0
    __declspec(noinline) ~CNetLayerIdQueue() throw()
    {
    }
    unsigned short PopFront(); // 0x00A42010
    ECBase::ECList<unsigned short> ids;
};
