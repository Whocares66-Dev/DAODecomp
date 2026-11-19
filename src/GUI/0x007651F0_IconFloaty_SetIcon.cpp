// Candidate for 0x007651F0 IconFloaty::SetIcon.

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
template<> struct vector<void*> {
    void push_back(void* value);
};
struct wstring {
};
}

class IconFloaty {
public:
    int pad0[5];
    int unk14;
    void SetIcon(const std::wstring* name);
};

extern std::vector<void*> g_floatyBatchUpdateIconIDs;
extern std::vector<std::wstring> g_floatyBatchUpdateIconNames;

// FUNCTION: 0x007651F0
void IconFloaty::SetIcon(const std::wstring* name)
{
    g_floatyBatchUpdateIconIDs.push_back(&this->unk14);
    g_floatyBatchUpdateIconNames.push_back(*name);
}
