namespace std {
struct wstring {
    int unk0;
    wchar_t buffer[8];
    unsigned int size;
    unsigned int capacity;
    wstring();
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
struct CreaturePoolEntry { std::wstring name; };
class CreaturePoolRef {
public:
    CreaturePoolEntry* entry;
    std::wstring GetName();
};
// FUNCTION: 0x0069E280
std::wstring CreaturePoolRef::GetName() {
    std::wstring result;

    if (entry) result = entry->name;
    return result;
}


