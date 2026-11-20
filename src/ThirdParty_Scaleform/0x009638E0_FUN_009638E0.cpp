struct DAOHashTable { int unk0; unsigned mask; };
class DAOHashOwner { public: DAOHashTable* table; int Lookup(const unsigned char* key); };
class GFxFontData {
public:
    int vfunction0(); int vfunction1(); int vfunction2(); int vfunction3(); int vfunction4(); int vfunction5(); int vfunction6(); int vfunction7(); int vfunction8(); int vfunction9();
    char pad0[0x44]; DAOHashOwner fontData;
    float vfunction10(unsigned short a, unsigned short b);
};
// Looks up a pair of character codes and returns its stored float value.
// FUNCTION: 0x009638E0
float GFxFontData::vfunction10(unsigned short a, unsigned short b)
{
    unsigned short key[2] = { a, b };
    int i = fontData.Lookup((const unsigned char*)key);
    if (i >= 0) {
        unsigned* entries = *(unsigned**)&fontData;
        float* value = (float*)(entries + (i * 3 + 3));
        if (value != 0) { *(volatile float*)key = value[1]; return *(volatile float*)key; }
    }
    return 0.0f;
}




