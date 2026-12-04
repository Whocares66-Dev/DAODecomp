#pragma once
// One loaded sound project (the address library's SoundProjectMap values;
// vftable 0x00AFF1AC, 6 slots), created by the renderer's CreateContentBank
// (slot 9; CContentRenderer_FMOD 0x005BE4B0) and kept by name in
// SoundProjectMap. Size 0x50. From the exe:
// - name +0x04: an ECString (CContentBank_FMOD::Load 0x005C2050 appends ".fev"
// through ECString::operator+ and narrows
//   it with ECString::ToNarrow 0x004C3AE0; SoundProjectMap::LoadProject assigns
//   it with ECString::operator=);
// - users +0x20: 1 after the constructor 0x005BDFD0, counted up by
// SoundProjectMap::LoadProject 0x005B9620 and down by
//   the destructor 0x005BE080;
// - soundSets +0x24: Map<int, ECDynArray<int>*>
// (SoundManager::AddSoundSetEntries 0x005B8970 inserts a new
//   ECDynArray (0x0040D610) through the tree's operator[] 0x005B8690;
//   PickRandomSoundSetEntry 0x005B8890 reads the elements through
//   ECDynArray<int>::At 0x005B74E0, whose default is ECDynArray<int>::s_default
//   0x00C2A8D4); the destructor frees every array (Core::ClearMapOfOwnedVectors
//   0x005BDF30);
// - lastPlayed +0x38: Map<int, int>, the entry last picked per set
// (PickRandomSoundSetEntry's operator[] 0x00842F10;
//   AddSoundSetEntries leaves it out of the refilled set);
// - handle +0x4C: the FMOD event project, loaded and released by
// CContentBank_FMOD.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

namespace FMOD
{
class EventProject;
}

namespace EclipsePrivate
{
class CContentBank
{
  public:
    CContentBank();
    virtual ~CContentBank();
    virtual bool Load();
    virtual bool PrecacheGroup(ECBase::ECString *group, bool precache);
    virtual bool Precache(bool precache);
    virtual unsigned GetMemoryUsedKB()
    {
        return -1;
    }
    virtual bool GetGroupProperty(ECBase::ECString *group, ECBase::ECString *property, int *value);

    ECBase::ECString name;                         // +0x04
    int users;                                     // +0x20
    Map<int, ECBase::ECDynArray<int> *> soundSets; // +0x24
    Map<int, int> lastPlayed;                      // +0x38
    FMOD::EventProject *handle;                    // +0x4C
};

typedef char CContentBank_size_check[sizeof(CContentBank) == 0x50 ? 1 : -1];
} // namespace EclipsePrivate
