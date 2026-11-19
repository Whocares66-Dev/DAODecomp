namespace std {
    struct wstring;
}

class ScriptBackend {
public:
    int pad0[0x14 / 4];
    unsigned int unk14;
    void FUN_004C1360(unsigned int index, std::wstring* str, int zero, int minusOne);
    void ForScript_InsertString(std::wstring* str, unsigned int index);
};

// FUNCTION: 0x004C25D0
void ScriptBackend::ForScript_InsertString(std::wstring* str, unsigned int index)
{
    if (index <= unk14) {
        FUN_004C1360(index, str, 0, -1);
    }
}
