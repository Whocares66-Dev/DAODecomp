#include <intrin.h>
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) { return first[i]; }
};
}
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
