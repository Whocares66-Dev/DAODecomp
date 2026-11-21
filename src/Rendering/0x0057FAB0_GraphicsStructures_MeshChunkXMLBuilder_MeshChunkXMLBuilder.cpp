#define wstring internal_wstring
#include <vector>
#undef wstring
namespace std { class wstring { char data[28]; public: ~wstring(); }; }



namespace GraphicsStructures {

class XMLBuilder {
public:
    virtual ~XMLBuilder() {}
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void Finish() = 0;
    int pad4;
};

}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int pad[1];
};
}

class ChunkElement {
public:
    virtual ~ChunkElement();
};

namespace GraphicsStructures {

class MeshChunkXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MeshChunkXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    virtual void vf0C();
    virtual void* TakeMeshChunk();
    virtual void AddStream(void* streamBuilder);
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attrs);
    virtual bool EndChildElement(void* name, void* child, unsigned char* done);
    int pad0[2];
    ChunkElement* meshChunk; // +0x18
    std::wstring name;       // +0x1c
    int pad1;                // +0x38
    std::vector<ChunkElement*> chunks;
    int pad3[3];
    char* buf58;
    char* buf5c;
};

}

// FUNCTION: 0x0057FAB0
GraphicsStructures::MeshChunkXMLBuilder::~MeshChunkXMLBuilder()
{
    delete meshChunk;
    for (std::vector<ChunkElement*>::const_iterator it = chunks.begin(); it != chunks.end(); ++it) { delete *it; }
    delete buf58;
    delete buf5c;
}

