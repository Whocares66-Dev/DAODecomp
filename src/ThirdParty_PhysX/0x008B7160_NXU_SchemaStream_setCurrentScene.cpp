// Candidate for 0x008B7160 NXU::SchemaStream::setCurrentScene. Check: python tools/daocheck.py <this file>

namespace NXU {

class SchemaStream {
public:
	void setCurrentScene(unsigned int scene);

private:
	char _pad[700];
	unsigned int m_currentScene;
};

}

// FUNCTION: 0x008B7160
void NXU::SchemaStream::setCurrentScene(unsigned int scene)
{
	m_currentScene = scene;
}
