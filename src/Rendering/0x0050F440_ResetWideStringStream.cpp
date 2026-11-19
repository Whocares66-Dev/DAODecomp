// Candidate for 0x0050F440 ResetWideStringStream.
#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    void FUN_004C4BC0(void* p);
};

struct ios_base {
    char pad0[0x28];
    int unk28;
    void clear(int state, bool reraise);
};
}

class WideStringStream : public virtual std::ios_base {
public:
    int pad0;
    int unk8;
    void* ResetWideStringStream(std::wstring s);
};

// FUNCTION: 0x0050F440
void* WideStringStream::ResetWideStringStream(std::wstring s) {
    int state = this->unk28 != 0 ? 0 : 4;
    this->clear(state, false);
    void* p = &this->unk8;
    s.FUN_004C4BC0(p);
    return this;
}
