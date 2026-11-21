#pragma once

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
    std::wstring name;  // +0x0 own, 3 files; also: std::wstring text (used, 1 files), ? d (used, 5 files), ? data (used, 2 files); overlapped by weaker: ? d +0x10
    std::wstring desc;  // +0x1C own, 3 files; also: int[10] data (used, 1 files), ECBase::ECString a, b (used, 1 files), std::wstring path (used, 1 files)
    float f38;  // +0x38 own, 3 files; also: float weightA (used, 1 files), ? c (used, 1 files), ? x (used, 1 files)
    float f3c;  // +0x3C own, 3 files; also: float c, d (used, 1 files), float weightB (used, 1 files), ? y (used, 1 files)
    int i40;  // +0x40 own, 3 files; also: ActionPlayAnimation* action (used, 1 files), int e (used, 1 files), int flags (used, 1 files)
};
}
}
}
