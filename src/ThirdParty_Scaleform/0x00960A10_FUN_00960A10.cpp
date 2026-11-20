struct PageTable { int pad[3]; unsigned char** pages; };
struct Reader { PageTable* object; int pad04; unsigned GetByte(unsigned index) const; };
struct Decoder {
    PageTable* table;
    unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    int decode(unsigned value, unsigned* out);
    void FUN_0095F1A0(unsigned idx);
    void FUN_0095E000();
};
struct FUN_00960A10_owner {
    int pad0[4];
    Reader reader;
    unsigned unk18;
    void FUN_00960A10(unsigned index, Decoder* decoder);
};
// FUNCTION: 0x00960A10
void FUN_00960A10_owner::FUN_00960A10(unsigned index, Decoder* decoder) {
    unsigned value = reader.GetByte(unk18 + index * 8 + 4);
    decoder->FUN_0095F1A0(value);
    unsigned* out = (unsigned*)((char*)decoder + 0x18);
    decoder->unk04 += decoder->decode(decoder->unk04, out);
    decoder->FUN_0095E000();
}

