namespace NXU {
class SchemaStream {
public:
    void setCurrentShape(unsigned int shape);
private:
    char _pad[0x2c8];
    unsigned int m_currentShape;
};
}

// FUNCTION: 0x008B7170
void NXU::SchemaStream::setCurrentShape(unsigned int shape)
{
    m_currentShape = shape;
}
