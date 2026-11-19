namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace SmartData {
class TokenPath {
public:
    std::wstring text;        // +0x00 (0x1c bytes)
    int unk1C[28];            // +0x1c .. +0x88
    int segs[64][2];

    void* operator=(const TokenPath& other);
};
}

// FUNCTION: 0x005C6030
void* SmartData::TokenPath::operator=(const TokenPath& other)
{
    text = other.text;
    unk1C[0] = other.unk1C[0];
    unk1C[1] = other.unk1C[1];
    unk1C[2] = other.unk1C[2];
    unk1C[3] = other.unk1C[3];
    unk1C[4] = other.unk1C[4];
    unk1C[5] = other.unk1C[5];
    unk1C[6] = other.unk1C[6];
    unk1C[7] = other.unk1C[7];
    unk1C[8] = other.unk1C[8];
    unk1C[9] = other.unk1C[9];
    unk1C[10] = other.unk1C[10];
    unk1C[11] = other.unk1C[11];
    unk1C[12] = other.unk1C[12];
    unk1C[13] = other.unk1C[13];
    unk1C[14] = other.unk1C[14];
    unk1C[15] = other.unk1C[15];
    unk1C[16] = other.unk1C[16];
    unk1C[17] = other.unk1C[17];
    unk1C[18] = other.unk1C[18];
    unk1C[19] = other.unk1C[19];
    unk1C[20] = other.unk1C[20];
    unk1C[21] = other.unk1C[21];
    unk1C[22] = other.unk1C[22];
    unk1C[23] = other.unk1C[23];
    unk1C[24] = other.unk1C[24];
    unk1C[25] = other.unk1C[25];
    unk1C[26] = other.unk1C[26];
    unk1C[27] = other.unk1C[27];
    return this;
}
