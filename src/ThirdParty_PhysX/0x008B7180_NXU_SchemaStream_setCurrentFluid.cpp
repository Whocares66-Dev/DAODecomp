namespace NXU {
class SchemaStream {
public:
    void setCurrentFluid(unsigned int fluid);
private:
    char _pad[0x2d0];
    unsigned int m_currentFluid;
};
}

// FUNCTION: 0x008B7180
void NXU::SchemaStream::setCurrentFluid(unsigned int fluid)
{
    m_currentFluid = fluid;
}