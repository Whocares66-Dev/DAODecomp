// Candidate for 0x005C7CE0 SmartData::TokenStringObserver::Refresh. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
struct TokenStringObserver {
    void Resolve(void* skipOwner);  // 0x005C7AC0
    void Refresh();
};
}

// FUNCTION: 0x005C7CE0
void SmartData::TokenStringObserver::Refresh() {
    Resolve(0);
}
