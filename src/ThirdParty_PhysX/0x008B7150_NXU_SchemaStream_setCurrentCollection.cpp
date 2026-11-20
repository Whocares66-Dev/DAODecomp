namespace NXU {

class SchemaStream {
public:
	void setCurrentCollection(unsigned int collection);

private:
	char _pad[0x2b8];
	unsigned int m_currentCollection;
};

}

// FUNCTION: 0x008B7150
void NXU::SchemaStream::setCurrentCollection(unsigned int collection)
{
	m_currentCollection = collection;
}
