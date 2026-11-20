class GFxFontData {
public:
    int pad0[13];
    int* unk34;
    bool FUN_009626F0();
};

// Tests whether the pointer at offset 0x34 and its pointee are nonzero.
// FUNCTION: 0x009626F0
bool GFxFontData::FUN_009626F0() {
    int* p = unk34; int v; if(!p) v = (int)p; else v = *p; return v != 0;
}
