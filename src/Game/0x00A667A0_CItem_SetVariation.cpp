// Candidate for 0x00A667A0 CItem::SetVariation.

struct wstring_s {
    int pad[7];
    ~wstring_s() {}
};

namespace Items {
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, void* modelName, void* iconName);
}

class CItem {
public:
    char pad0[0x24];
    unsigned short baseItemRow;
    unsigned char variation;
    char pad1[0x30 - 0x27];
    wstring_s modelName;
    wstring_s iconName;
    void SetVariation(unsigned char variation);
};

// FUNCTION: 0x00A667A0
void CItem::SetVariation(unsigned char variation)
{
    Items::GetVariationNames(baseItemRow, variation, &modelName, &iconName);
    this->variation = variation;
}
