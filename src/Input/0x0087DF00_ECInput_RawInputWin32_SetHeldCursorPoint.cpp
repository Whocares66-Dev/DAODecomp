// Candidate for 0x0087DF00 ECInput::RawInputWin32::SetHeldCursorPoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECInput {
class RawInputWin32 {
public:
    void SetHeldCursorPoint(void* point);
    int unk0;
    int cursorX;
    int cursorY;
};
}

// FUNCTION: 0x0087DF00
void ECInput::RawInputWin32::SetHeldCursorPoint(void* point)
{
    int* p = (int*)point;
    cursorX = p[0];
    cursorY = p[1];
}
