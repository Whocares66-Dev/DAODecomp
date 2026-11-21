#include <vector>
#include <string>
#include <algorithm>
#include <utility>

struct OnlineRec68 {
    int data[17];
    OnlineRec68& operator=(const OnlineRec68&);
    bool operator==(const OnlineRec68&) const;
    bool operator<(const OnlineRec68&) const;
};

// FUNCTION: 0x00492200 stdext::_Unchecked_move_backward<OnlineRec68*,OnlineRec68*>
OnlineRec68* (*g_0_0)(OnlineRec68*, OnlineRec68*, OnlineRec68*) =
    &stdext::_Unchecked_move_backward<OnlineRec68*, OnlineRec68*>;
