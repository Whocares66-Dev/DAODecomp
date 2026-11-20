class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int baseData[3];
    GRefCountBaseImpl();
    void SetRefCountMode(int mode) throw();
};

class GFxGradientData : public GRefCountBaseImpl {
public:
    unsigned char field_10;
    unsigned char field_11;
    unsigned short field_12;
    unsigned int field_14;
    float field_18;
    virtual ~GFxGradientData() throw();
    void FUN_009CEC10(unsigned short value) throw();
    GFxGradientData(unsigned char a, unsigned int b, unsigned char c);
};

// Initializes gradient data and its reference-counting mode.
// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(unsigned char a, unsigned int b, unsigned char c)
    : GRefCountBaseImpl()
{
    SetRefCountMode(1);
    field_11 = a;
    field_14 = 0;
    field_12 = 0;
    FUN_009CEC10((unsigned short)b);
    field_18 = 0.0f;
    field_10 = c;
}




