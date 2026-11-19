namespace std {
struct wstring {
    char pad0[0x1c];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class WeaponSetRecord {
public:
    WeaponSetRecord(int id, const std::wstring& tree, const std::wstring& overlay);
    int styleId;
    std::wstring nameA;
    std::wstring nameB;
};

// FUNCTION: 0x007C3410
WeaponSetRecord::WeaponSetRecord(int id, const std::wstring& tree, const std::wstring& overlay)
{
    styleId = id;
    nameA = tree;
    nameB = overlay;
}
