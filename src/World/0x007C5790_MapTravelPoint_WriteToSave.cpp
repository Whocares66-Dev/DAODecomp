namespace Gff4 {
class BlockRef {
public:
    void SetFloat(unsigned int fieldId, float* value);
};
}

class Attr {
public:
    int pad0[4];
    float GetFloat_0xC();
};

class MapTravelPoint {
public:
    int pad0[0x58 / 4];   // +0x00 .. +0x54
    Attr x;               // +0x58
    Attr y;               // +0x68
    void WriteToSave(void* writer);
};

// FUNCTION: 0x007C5790
void MapTravelPoint::WriteToSave(void* writer)
{
    Gff4::BlockRef* w = reinterpret_cast<Gff4::BlockRef*>(writer);
    if (*(int*)writer != 0) {
        float v = x.GetFloat_0xC();
        w->SetFloat(0x419a, &v);
        v = y.GetFloat_0xC();
        w->SetFloat(0x419b, &v);
    }
}
