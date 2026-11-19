// Candidate for 0x00A66770 CItem::SetBaseItem.

namespace std {
class wstring {
public:
    int _pad[7];
};
}

namespace Items {
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, std::wstring* modelName, std::wstring* iconName);
}

class CItem {
public:
    int pad0[9];
    unsigned short baseItemRow;   // +0x24
    unsigned char variation;      // +0x26
    int pad1[2];
    std::wstring modelName;       // +0x30
    std::wstring iconName;        // +0x4C

    void SetBaseItem(unsigned short baseItemId);
};

// FUNCTION: 0x00A66770
void CItem::SetBaseItem(unsigned short baseItemId)
{
    Items::GetVariationNames(baseItemId, variation, &modelName, &iconName);
    baseItemRow = baseItemId;
}
