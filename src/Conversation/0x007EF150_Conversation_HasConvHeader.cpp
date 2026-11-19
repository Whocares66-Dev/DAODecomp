class Conversation {
public:
    int* namePtr;
    unsigned int nameLen;
    char pad0[0x20 - 8];
    int HasConvHeader();
};

// FUNCTION: 0x007EF150
int Conversation::HasConvHeader()
{
    int* p = namePtr;
    if (p != 0 && nameLen > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456
        && p[3] == 0x564e4f43 && p[4] == 0x312e3056)
        return 1;
    return 0;
}
