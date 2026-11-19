// Candidate for 0x004D1C30 LocString::AssignText. Check: python tools/daocheck.py <this file>

class LocString {
public:
    LocString* AssignText(const wchar_t* text);
    void Reset();
    void SetText(const wchar_t* text);
};

// FUNCTION: 0x004D1C30
LocString* LocString::AssignText(const wchar_t* text)
{
    Reset();
    SetText(text);
    return this;
}
