#include <windows.h>

namespace std {
struct wstring {
    int unk0;
    const wchar_t* ptr;
    int unk8[4];
    unsigned capacity;
    __forceinline const wchar_t* c_str() const {
        return capacity >= 8 ? ptr : (const wchar_t*)&ptr;
    }
};
}

class ECFileAccess {
public:
    static bool CopyFile(const std::wstring& source, const std::wstring& destination, bool failIfExists);
};

// FUNCTION: 0x004C8FC0
bool ECFileAccess::CopyFile(const std::wstring& source, const std::wstring& destination, bool failIfExists) {
const wchar_t* d=destination.c_str(); const wchar_t* s=source.c_str(); int r=CopyFileW(s,d,failIfExists); if (r>0) return true; return false;
}
