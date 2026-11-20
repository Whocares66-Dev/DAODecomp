namespace NXU {

class SchemaStream {
public:
	void setCurrentCloth(unsigned int cloth);

private:
	char _pad[0x2cc];
	unsigned int m_currentCloth;
};

}

// FUNCTION: 0x008B7190
void NXU::SchemaStream::setCurrentCloth(unsigned int cloth)
{
	m_currentCloth = cloth;
}
