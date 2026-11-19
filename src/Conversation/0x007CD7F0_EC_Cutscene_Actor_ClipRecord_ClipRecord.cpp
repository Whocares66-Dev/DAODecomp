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

// FUNCTION: 0x007CD7F0
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ClipRecord& src)
    : name(src.name), desc(src.desc)
{
    f38 = src.f38;
    f3c = src.f3c;
    i40 = src.i40;
}
