#include <vector>
#include <string>
#include <algorithm>
#include <utility>

struct OnlineRec84 {
    int data[21];
    OnlineRec84& operator=(const OnlineRec84&);
    bool operator==(const OnlineRec84&) const;
    bool operator<(const OnlineRec84&) const;
};

// FUNCTION: 0x0047CBB0 stdext::_Unchecked_move_backward<OnlineRec84*,OnlineRec84*>
OnlineRec84* (*g_0_0)(OnlineRec84*, OnlineRec84*, OnlineRec84*) =
    &stdext::_Unchecked_move_backward<OnlineRec84*, OnlineRec84*>;
