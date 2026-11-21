class LodOwner;

class LodManager {
public:
    char pad0[0x28];
    bool unk28;
    char pad1[0x5c - 0x29];
    float bandData[45];

    bool UpdateOrigin();
    float BandDistance(LodOwner* obj, bool flag);
    int BandOfObject(LodOwner* obj, bool flag);
};

// FUNCTION: 0x006173C0
int LodManager::BandOfObject(LodOwner* obj, bool flag)
{
    int band = 3;
    if (unk28) {
        UpdateOrigin();
        float distance = BandDistance(obj, flag);
        for (int i = 0; i < 3; ++i) {
            if (distance < bandData[i * 15]) {
                band = i;
                break;
            }
        }
    } else {
        band = 0;
    }
    return band;
}
