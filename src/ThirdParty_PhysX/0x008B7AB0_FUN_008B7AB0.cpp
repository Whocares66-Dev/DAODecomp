class SchemaStream
{
  public:
    char pad0[0x9f];
    unsigned char flag9F;
    void read(unsigned int param);
    void readMem(void *destination, unsigned int size);
    void FUN_008B7AB0(unsigned int *param);
};

// FUNCTION: 0x008B7AB0
void SchemaStream::FUN_008B7AB0(unsigned int *param)
{
    if (flag9F)
    {
        read((unsigned int)param + 3);
        read((unsigned int)param + 2);
        read((unsigned int)param + 1);
        read((unsigned int)param);
        return;
    }
    readMem(param, 4);
}
