#pragma once

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

struct AreaBox { float f0, f1, f2; };
struct AreaNamed { float f0, f1, f2; };

class AreaEntry {
public:
    AreaBox box;
    AreaNamed named;
    std::wstring name;
    std::wstring path;
    AreaEntry();
    ~AreaEntry();
};
