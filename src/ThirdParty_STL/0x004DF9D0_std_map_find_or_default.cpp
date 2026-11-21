// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x1b. Real VC8 hash_map find inlines _Hash::find and calls _Hash::lower_bound; pointer-to-member find changes registers and bytes, stand-in attempts worsen code. NAME: 0x00891200 stdext::hash_map<int,Input::BindingList>::find cannot be right because VC8 xhash find forwards to lower_bound and the byte-identical candidate calls the latter.
#include <hash_map>
namespace Input { struct BindingList { int data[8]; }; }
struct BindingLookup {
    typedef stdext::hash_map<int, Input::BindingList> Map;
    Map map;
    int pad;
    Input::BindingList fallback;
    Input::BindingList* find_or_default(const int* key);
};
// FUNCTION: 0x004DF9D0
Input::BindingList* BindingLookup::find_or_default(const int* key) {
    if (!map.empty()) {
        Map::iterator it = map.find(*key);
        if (it != map.end()) return &it->second;
    }
    return &fallback;
}

