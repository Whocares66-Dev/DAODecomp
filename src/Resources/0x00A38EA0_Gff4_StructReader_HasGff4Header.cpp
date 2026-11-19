namespace Gff4 {
struct StructReader {
    unsigned int* image;
    unsigned int imageSize;
    int HasGff4Header();
};
}

// FUNCTION: 0x00A38EA0
int Gff4::StructReader::HasGff4Header()
{
    unsigned int* p = image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456) {
        return 1;
    }
    return 0;
}
