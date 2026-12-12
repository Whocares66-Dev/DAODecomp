#pragma once
// The sound projects by name: a WStringMap of content banks
// (EclipsePrivate::CContentBank) (0x2C bytes), its default 0 (0x005B8B40 pushes
// 0 for the map's constructor). The destructor 0x005B8B50 deletes every project
// through ClearAndDeleteValues (0x005B7BC0, by its thunk 0x005B8330).
#include "WStringMap.h"
namespace ECBase { class ECString; }

namespace EclipsePrivate
{
class CContentBank;
}

class SoundProjectMap
{
  public:
    SoundProjectMap();
    ~SoundProjectMap();
    bool Initialize(); // 0x004137C0 (folded Stub::ReturnTrue)
    unsigned char LoadProject(const ECBase::ECString *name,
                              unsigned char precache); // 0x005B9620: an ECString (size read at +0x14)
    unsigned char UnloadProject(const ECBase::ECString *name, unsigned char force); // 0x005B82A0
    WStringMap<EclipsePrivate::CContentBank *> map;
};
