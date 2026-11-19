namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class ClipRecord {
public:
    ClipRecord(const std::wstring& name, const std::wstring& clipName, float start, float stop, void* action);
    ClipRecord(const ClipRecord& src);
    std::wstring name;
    std::wstring desc;
    float f38;
    float f3c;
    int i40;
};
}
}
}

// FUNCTION: 0x007CCD70
EC::Cutscene::Actor::ClipRecord::ClipRecord(const std::wstring& n, const std::wstring& clipName, float start, float stop, void* action)
    : name(n), desc(clipName)
{
    f38 = start;
    i40 = (int)action;
    f3c = stop;
}
