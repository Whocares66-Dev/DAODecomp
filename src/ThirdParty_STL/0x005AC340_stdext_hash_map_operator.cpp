// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x005AB940 stdext::hash_map<const wchar_t *,?>::equal_range cannot be right because the actual VC8 hash_map::operator[] generated from hash_map header calls _Hash<>::lower_bound at this address; candidate matches all 135 bytes, score 4 solely from this name mismatch.
#include <hash_map>
struct Value {
    int a, b;
    Value() : a(0), b(-1) {}
};
// FUNCTION: 0x005AC340 stdext::hash_map<wchar_t const *,Value>::operator[]
template class stdext::hash_map<const wchar_t*, Value>;
