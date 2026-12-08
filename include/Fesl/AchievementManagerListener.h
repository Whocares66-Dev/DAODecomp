#pragma once
// Drafted by tools/gen_headers.py for Fesl::AchievementManagerListener: verify
// and fix; every line is from what matched files prove. sizeof 0x4 (structs.csv
// / matched files), 14 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Fesl
{
class AchievementGrantList;
class AchievementGrant;
class AchievementAward;
template <class T> class AwardResultMapImpl;

class AchievementManagerListener
{
  public:
    // Inline (~OnlineFeatures 0x0048CE60 stores the vftable itself); out-of-line copy 0x00474080
    // for OnlineFeatures' constructor unwinding, scalar deleting destructor 0x00474090.
    virtual ~AchievementManagerListener() // new slot 0
    {
    }
    virtual void vf04(AchievementAward *award, int status) = 0; // new slot 1, 0x008E17D6
    virtual void vf08(AchievementAward *award, int status) = 0; // new slot 2, 0x008E17D6
    virtual void vf0C(void *subject, int status) = 0;           // new slot 3, 0x008E17D6
    virtual void vf10(void *subject, int status) = 0;           // new slot 4, 0x008E17D6
    virtual void OnAwardGranted(AchievementGrant *award,
                                int errorCode) = 0; // new slot 5, 0x008E17D6
    virtual void OnAwardRemoved(AchievementGrant *award,
                                int errorCode) = 0;    // new slot 6, 0x008E17D6
    virtual void vf1C(void *subject, int status) = 0;  // new slot 7, 0x008E17D6
    virtual void OnAwardsRetrieved(int errorCode) = 0; // new slot 8, 0x008E17D6
    virtual void vf24(int status) = 0;                 // new slot 9, 0x008E17D6
    virtual void OnAchievementListReceived(AchievementGrantList *list, int result,
                                           AwardResultMapImpl<AchievementGrant> *errors) = 0; // new slot 10, 0x008E17D6
    virtual void OnClientError(int code, int a,
                               int b) = 0;                          // new slot 11, 0x008E17D6
    virtual void vf30(void *awards, int status, void *results) = 0; // new slot 12, 0x008E17D6
    virtual void vf34(void *awards, int status, void *results) = 0; // new slot 13, 0x008E17D6
};
} // namespace Fesl
typedef char Fesl__AchievementManagerListener_size[sizeof(Fesl::AchievementManagerListener) == 0x4 ? 1 : -1];
