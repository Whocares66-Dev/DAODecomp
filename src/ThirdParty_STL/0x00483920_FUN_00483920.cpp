namespace std {
struct wstring {
    int unk0[7];
    wstring();
    wstring(const wstring&);
    ~wstring();
};
}
class ListWithDefault {
public:
    ListWithDefault(std::wstring d);
    ~ListWithDefault();
};
class IniFile {
public:
    IniFile();
    std::wstring unk0;
    ListWithDefault unk1C;
};
// Constructs the string and default-initialized list.
// FUNCTION: 0x00483920
IniFile::IniFile() : unk1C(std::wstring()) {}
