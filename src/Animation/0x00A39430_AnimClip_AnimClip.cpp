class Resources {
public:
    unsigned char flag;
    int Size();
    void* Data();
    void Release();
    Resources(const Resources& other);
    ~Resources() { Release(); }
};

class AnimClip {
public:
    AnimClip(Resources a, unsigned int b);
    int GetLengthMs();
    bool GetGobTranslation(int timeMs, float* out);

    struct Span {
        void* data;
        unsigned int size;
        Span(void* d, unsigned int s) : data(d), size(s) {}
    } span;
    Resources resource;
    unsigned int animId;
    struct V3 {
        float x, y, z;
        V3() : x(0.0f), y(0.0f), z(0.0f) {}
    } startTranslation;
    int unk1C;
    V3 endTranslation;
};

// FUNCTION: 0x00A39430
AnimClip::AnimClip(Resources a, unsigned int b) : span(a.Data(), a.Size()), resource(a), animId(b)
{
    GetGobTranslation(0, &startTranslation.x);
    GetGobTranslation(GetLengthMs(), &endTranslation.x);
}
