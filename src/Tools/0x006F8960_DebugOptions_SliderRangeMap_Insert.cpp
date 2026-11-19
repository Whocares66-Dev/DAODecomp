namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace DebugOptions {
struct Range {
    float a;
    float b;
};

struct Tmp12 {
    int a;
    int b;
    int c;
};

struct KeyRange {
    std::wstring first;
    Range second;
    KeyRange(const std::wstring& f, const Range& s) : first(f), second(s) {}
};

struct Node {
    int pad[2];
    bool found;
};

class SliderRangeMap {
public:
    bool Insert(const std::wstring& name, const Range& range);
private:
    Node* FUN_006F87B0(Tmp12* out, const std::wstring* key);
};
}

// FUNCTION: 0x006F8960
bool DebugOptions::SliderRangeMap::Insert(const std::wstring& name, const Range& range)
{
    KeyRange kr(name, range);
    Tmp12 out;
    Node* node = FUN_006F87B0(&out, &kr.first);
    return node->found;
}
