namespace std {
struct wstring {
    wchar_t buf[14];
    wstring();
    wstring(const char* text);
    ~wstring();
    unsigned int find(const wstring& sub, unsigned int pos);
};
}

struct Key { std::wstring s; __forceinline Key(const char* x):s(x) {} __forceinline operator const std::wstring&() const { return s; } };
struct CRules {
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};
extern CRules* g_rules;

// FUNCTION: 0x0069F030
bool __cdecl IsCombatHumanoid(int aprRow)
{
    bool found = false;
    std::wstring rowText;
    if (g_rules != 0) {
        if (g_rules->GetString(2, aprRow, 0xde80b418, &rowText)) {
            bool hit;
            {
                hit = rowText.find(Key("combat_humanoid"), 0) != -1;
            }
            if (hit) {
                found = true;
            }
        }
    }
    return found;
}

