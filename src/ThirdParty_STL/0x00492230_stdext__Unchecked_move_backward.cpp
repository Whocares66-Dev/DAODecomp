#include <vector>
#include <string>
#include <algorithm>
#include <utility>
struct OnlineRec48 {
    int data[12];
    OnlineRec48& operator=(const OnlineRec48&);
    bool operator==(const OnlineRec48&) const;
    bool operator<(const OnlineRec48&) const;
};
// FUNCTION: 0x00492230 stdext::_Unchecked_move_backward<OnlineRec48*,OnlineRec48*>
OnlineRec48* (*g_0_0)(OnlineRec48*, OnlineRec48*, OnlineRec48*) =
    &stdext::_Unchecked_move_backward<OnlineRec48*, OnlineRec48*>;
