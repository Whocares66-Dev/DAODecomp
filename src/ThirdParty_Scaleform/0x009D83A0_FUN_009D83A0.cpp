struct GFxHashNode { void FUN_009D8080(const unsigned short* text, unsigned hash); void FUN_009D83A0(const unsigned short* text); };
// Hashes two bytes in reverse order and forwards the value with the input.
// FUNCTION: 0x009D83A0
void GFxHashNode::FUN_009D83A0(const unsigned short* text) {
    unsigned i = 2;
    unsigned hash = 0x1505;
    do {
        hash = hash * 0x1003f + ((const unsigned char*)text)[--i];
    } while ((unsigned)i > 0);
    FUN_009D8080(text, hash);
}
