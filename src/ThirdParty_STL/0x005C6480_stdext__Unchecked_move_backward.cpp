#include <vector>
#include <string>
#include <algorithm>
#include <utility>

namespace SmartData {
struct TokenPath {
    int d[35];
    TokenPath& operator=(const TokenPath&);
    bool operator==(const TokenPath&) const;
    bool operator<(const TokenPath&) const;
};
}

// FUNCTION: 0x005C6480 stdext::_Unchecked_move_backward<SmartData::TokenPath*,SmartData::TokenPath*>
SmartData::TokenPath* (*g_0_0)(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*) =
    &stdext::_Unchecked_move_backward<SmartData::TokenPath*, SmartData::TokenPath*>;
