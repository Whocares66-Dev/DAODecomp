// Candidate for 0x0048F710 OnlineFeatures::Clone.

class OnlineFeatures {
public:
    void* Clone();
    void* Clone() const;
};

// FUNCTION: 0x0048F710
void* OnlineFeatures::Clone()
{
    const OnlineFeatures* self = this;
    void* p = self->Clone();
    if (p != 0) {
        return (char*)p + 8;
    }
    return 0;
}
