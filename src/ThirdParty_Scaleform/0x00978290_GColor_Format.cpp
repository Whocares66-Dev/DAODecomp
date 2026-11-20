class GColor {
public:
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    void Format(char* buffer) const;
};
int __cdecl FUN_0090B0D0(char* dst, unsigned int size, const char* format, ...);

// FUNCTION: 0x00978290
void GColor::Format(char* buffer) const
{
    FUN_0090B0D0(buffer, 0x200, "RGBA: %d %d %d %d\n", blue, green, red, alpha);
}

