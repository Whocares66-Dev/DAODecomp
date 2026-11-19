namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const void* s);
};
}

extern int DAT_00adef14;

class CNetLayerPlayerInfo {
public:
    int inUse;
    ECBase::ECString name4;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int pad0[(0x50 - 0x30) / 4];
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    ECBase::ECString str60;
    ECBase::ECString str7c;
    ECBase::ECString str98;
    unsigned char unkB4;
    int unkB8;
    int pad1[(0xd8 - 0xbc) / 4];
    ECBase::ECString strD8;
    int unkF4;
    int unkF8;
    unsigned short unkFC;
    void Clear();
};

// FUNCTION: 0x00A41680
void CNetLayerPlayerInfo::Clear()
{
    this->inUse = 0;
    this->name4.Assign(&DAT_00adef14);
    this->unk20 = 0;
    this->unk28 = 0;
    this->unk2c = 0;
    this->unk50 = 0;
    this->unk54 = 0;
    this->unk58 = 0;
    this->unk5c = 0;
    this->str60.Assign(&DAT_00adef14);
    this->str98.Assign(&DAT_00adef14);
    this->strD8.Assign(&DAT_00adef14);
    this->unkF8 = 0;
    this->str7c.Assign(&DAT_00adef14);
    this->unkF4 = 0;
    this->unkB4 = 0;
    this->unkB8 = 0;
    this->unkFC = 0;
}
