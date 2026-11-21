namespace std {
struct wstring {
    char pad0[20];
    unsigned int size;
    int pad1;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};

template<class T>
struct vector {
    void push_back(const T& v);
};
}

class TintBlock {
public:
    TintBlock();
    std::wstring name;
    char pad[0xbc - 0x1c];
};

class CAppearance {
public:
    char pad0[0x18];
    unsigned char tattoo;
    char pad1[3];
    unsigned int skinTint;
    unsigned int bodyTint;
    char pad2[8];
    unsigned int hairColor;
    char pad3[0x50 - 0x30];
    unsigned char gender;
    char pad4[7];
    unsigned short appearanceType;
    unsigned char loaded;

    bool IsChestClothing() const;
    bool IsChestMassiveNoBoots() const;
    std::wstring PartModelName(unsigned int slot, int zero, bool flag);
    bool LoadSlotTints(void* record, unsigned int slot);
    void EquipmentPartName(std::wstring* out, unsigned char part);
    bool BodyModels(std::vector<std::wstring>* names, std::vector<TintBlock>* tints);
};

// FUNCTION: 0x0074B7E0
bool CAppearance::BodyModels(std::vector<std::wstring>* names, std::vector<TintBlock>* tints)
{
    std::wstring e8;
    unsigned char count = 3;
    if (IsChestClothing()) {
        count = 1;
    } else if (IsChestMassiveNoBoots()) {
        count = 2;
    }
    union { unsigned int value; unsigned char byte; } slot;
    slot.byte = 0;
    if (slot.byte < count) {
        do {
            e8 = PartModelName(slot.value, 0, true);
            if (e8.size != 0) {
                names->push_back(e8);
                TintBlock cc;
                LoadSlotTints(&cc, slot.value);
                EquipmentPartName(&cc.name, (unsigned char)slot.value);
                tints->push_back(cc);
            }
            slot.byte++;
        } while (slot.byte < count);
    }
    e8 = PartModelName(4, 0, true);
    if (e8.size != 0) {
        TintBlock cc;
        LoadSlotTints(&cc, 4);
        EquipmentPartName(&cc.name, 4);
        tints->push_back(cc);
    }
    e8 = PartModelName(5, 0, true);
    if (e8.size != 0) {
        TintBlock cc;
        LoadSlotTints(&cc, 5);
        EquipmentPartName(&cc.name, 5);
        tints->push_back(cc);
    }
    return true;
}
