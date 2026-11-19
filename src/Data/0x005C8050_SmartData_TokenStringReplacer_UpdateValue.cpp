namespace SmartData {

class TokenStringReplacer {
public:
    int pad0[12];
    unsigned short unk30;
    unsigned char unk32;

    void RefreshText();
    void RefreshEmbeddedText(void* paths);
    void UpdateValue();
};

}

// FUNCTION: 0x005C8050
void SmartData::TokenStringReplacer::UpdateValue()
{
    if (unk32 != 0) {
        RefreshText();
        return;
    }
    RefreshEmbeddedText(0);
}
