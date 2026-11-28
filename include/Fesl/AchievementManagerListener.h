#pragma once
// Drafted by tools/gen_headers.py for Fesl::AchievementManagerListener: verify
// and fix; every line is from what matched files prove. sizeof 0x4 (structs.csv
// / matched files), 14 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Fesl
{
class AchievementManagerListener
{
  public:
    virtual ~AchievementManagerListener(); // new slot 0, 0x00474090
    virtual void vf04() = 0;               // new slot 1, 0x008E17D6
    virtual void vf08() = 0;               // new slot 2, 0x008E17D6
    virtual void vf0C() = 0;               // new slot 3, 0x008E17D6
    virtual void vf10() = 0;               // new slot 4, 0x008E17D6
    virtual void OnAwardGranted(void *award,
                                int errorCode) = 0; // new slot 5, 0x008E17D6
    virtual void OnAwardRemoved(void *award,
                                int errorCode) = 0;    // new slot 6, 0x008E17D6
    virtual void vf1C() = 0;                           // new slot 7, 0x008E17D6
    virtual void OnAwardsRetrieved(int errorCode) = 0; // new slot 8, 0x008E17D6
    virtual void vf24() = 0;                           // new slot 9, 0x008E17D6
    virtual void OnAchievementListReceived(void *list, int result,
                                           int unused) = 0; // new slot 10, 0x008E17D6
    virtual void OnClientError(int code, int a,
                               int b) = 0; // new slot 11, 0x008E17D6
    virtual void vf30() = 0;               // new slot 12, 0x008E17D6
    virtual void vf34() = 0;               // new slot 13, 0x008E17D6
};
} // namespace Fesl
typedef char Fesl__AchievementManagerListener_size[sizeof(Fesl::AchievementManagerListener) == 0x4 ? 1 : -1];
