namespace SmartData {
class Attribute {
public:
    int value[4];
    int Get();
};
}

class Stub {
public:
    char GetByte_0xC();
    void* GetAddress_0xC();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    SmartData::Attribute* GetAt(unsigned int index);
};
}

class PartyTactics {
public:
    int pad0[0x88 / 4];
    int presetIdList[0x1c / 4];
    int pad1[(0xc4 - 0x88 - 0x1c) / 4];
    SmartData::Attribute presetIndex;
    SmartData::Attribute presetType;
    SmartData::Attribute dirty;

    int GetPresetId();
};

// FUNCTION: 0x007ADAB0
int PartyTactics::GetPresetId()
{
    int result = 0;
    do {
        if (presetType.Get() != 2) {
            break;
        }
        if (((Stub*)&dirty)->GetByte_0xC() != 0) {
            break;
        }
        if (presetIndex.Get() < 0) {
            break;
        }
        void* pv = ((Stub*)&presetIdList)->GetAddress_0xC();
        int* p = (int*)pv;
        int count = (p[1] == 0) ? 0 : (p[2] - p[1]) >> 4;
        if (presetIndex.Get() >= count) {
            break;
        }
        result = ((ECBase::ECDynArray<SmartData::Attribute>*)pv)->GetAt(presetIndex.Get())->Get();
    } while (0);
    return result;
}
