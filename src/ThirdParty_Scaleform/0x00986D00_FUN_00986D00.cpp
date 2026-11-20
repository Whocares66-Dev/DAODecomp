// Candidate for 0x00986D00 FUN_00986D00. Check: python tools/daocheck.py <this file>

// Scaleform-style cursor: resets the current pointer from buf, and if the byte there is '&' calls the member at 0x00986310.
class StreamCursor {
public:
    char* cur;      // +0x00
    char* buf;      // +0x04
    char* end;      // +0x08
    void* result;   // +0x0C
    bool flag;      // +0x10
    void FUN_00986310();
    void Advance();
};

// Object at +0x04 of the cursor; its method at 0x0090E7B0 takes one stack argument.
class StreamSub {
public:
    void* FUN_0090E7B0(void* arg);
};

// FUNCTION: 0x00986D00
void StreamCursor::Advance() {
    cur = buf;
    if (flag && *cur == '&') {
        FUN_00986310();
        return;
    }
    if (cur < end) {
        result = reinterpret_cast<StreamSub*>(&buf)->FUN_0090E7B0(&buf);
    }
}
