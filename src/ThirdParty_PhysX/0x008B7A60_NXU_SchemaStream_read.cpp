namespace NXU {

class SchemaStream {
public:
    void read(unsigned int param);
    void readMem(unsigned int param, int flag);
};

}

// FUNCTION: 0x008B7A60
void NXU::SchemaStream::read(unsigned int param)
{
    readMem(param, 1);
}
