class TiXmlAttribute {
public:
    void Print(void* cfile, int depth, void* str) const;
    void vfunction2(void* cfile, int depth);
};

// FUNCTION: 0x004B6AF0
void TiXmlAttribute::vfunction2(void* cfile, int depth)
{
    Print(cfile, depth, 0);
}
