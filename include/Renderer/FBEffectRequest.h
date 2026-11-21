#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Renderer {
class FBEffectRequest {
public:
    FBEffectRequest(int owner, const std::wstring& file, const std::wstring& effect);
    int owner;  // +0x0 own, 1 files
    std::wstring file;  // +0x4 own, 1 files
    std::wstring effect;  // +0x20 own, 1 files
};
}
