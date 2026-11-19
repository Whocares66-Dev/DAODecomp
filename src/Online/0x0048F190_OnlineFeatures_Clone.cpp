// Candidate for 0x0048F190 OnlineFeatures::Clone.

class OnlineFeatures {
public:
    OnlineFeatures(const OnlineFeatures& other);
    void* Clone();
private:
    int pad0[0x6f14 / 4];
};

// FUNCTION: 0x0048F190
void* OnlineFeatures::Clone()
{
    return new OnlineFeatures(*(OnlineFeatures*)((char*)this - 8));
}
