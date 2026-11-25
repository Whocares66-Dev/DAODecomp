#include "dao_vc8_intrin.h"
#include <vector>

namespace SmartData {
class TokenStringObserver {
public:
    void Update(float dt);
    void UpdateAll(float dt);
    static bool s_updateEnabled;
    static std::vector<TokenStringObserver*> s_all;
};
}

__forceinline SmartData::TokenStringObserver** GetSlot(std::vector<SmartData::TokenStringObserver*>& v, unsigned i) { if (i < v.size()) return &v[i]; return 0; }
// FUNCTION: 0x005C6430
void SmartData::TokenStringObserver::UpdateAll(float dt) {
    if (s_updateEnabled) {
        for (unsigned i = 0; i < s_all.size(); ++i) {
(*GetSlot(s_all, i))->Update(dt);
        }
    }
}
