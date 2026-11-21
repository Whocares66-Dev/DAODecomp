#include <windows.h>
#include <stdlib.h>

namespace std {
class wstring {
public:
    int unk00;
    union { wchar_t* ptr; wchar_t buf[8]; } text;
    unsigned int length;
    unsigned int capacity;
    __forceinline bool empty() const { return length == 0; }
    __forceinline const wchar_t* c_str() const {
        if (capacity >= 8) return text.ptr;
        return text.buf;
    }
};
}

class ScriptDebugger {
public:
    unsigned int GetTypeSize(const std::wstring& type);
private:
    char pad0[0x28];
    int* counts;
    int unk2C;
    int* offsets;
};

// FUNCTION: 0x00A3E2C0
unsigned int ScriptDebugger::GetTypeSize(const std::wstring& type)
{
    const std::wstring* t = &type;
    if (t->empty()) {
        return 4;
    }
    ScriptDebugger* self = this;
    wchar_t* p = (wchar_t*)&t->text;
    const wchar_t* s = t->c_str();
    short c;
    WideCharToMultiByte(0, 0, s, 2, (LPSTR)&c, 2, 0, 0);

    if ((char)c == 'i' || (char)c == 'f' || (char)c == 'o' || (char)c == 's' || (char)c == 'e') {
        return 4;
    } else {
        if ((char)c == 't') {
            p = (wchar_t*)t->c_str();
            int idx = _wtoi(p + 1);
            unsigned int total = 0;
            int n = self->counts[idx];
            for (int i = 0; i < n; ++i) {
                total += self->GetTypeSize(*(const std::wstring*)(self->offsets[idx] + i * 0x1c));
            }
            return total;
        }
        char d = (char)c - 'v';
        return (d != 0) ? 4 : 0;
    }
}
