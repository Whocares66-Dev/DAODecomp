int isspace(int c);

class TiXmlBase {
public:
    static int IsWhiteSpace(unsigned char c);
};

// FUNCTION: 0x004B70F0
int TiXmlBase::IsWhiteSpace(unsigned char c)
{
    if (isspace((unsigned int)c) != 0 || c == 10 || c == 13)
        return 1;
    return 0;
}
