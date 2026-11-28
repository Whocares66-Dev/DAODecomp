#pragma once
#include <list>

// A list of ids: the exe stores the std::list<unsigned short> (proxy word,
// sentinel node, size) then a default id.
class CNetLayerIdQueue
{
  public:
    CNetLayerIdQueue(unsigned short tag);
    unsigned short PopFront();
    std::list<unsigned short> ids;
    unsigned short tag;
};
