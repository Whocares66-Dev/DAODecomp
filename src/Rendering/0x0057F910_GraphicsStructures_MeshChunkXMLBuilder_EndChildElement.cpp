extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    virtual ~MeshChunkXMLBuilder() {}
    virtual void ReadAttributes(const wchar_t** attributes) {}
    virtual void Finish() {}
    virtual void vf0C() {}
    virtual void* TakeMeshChunk() { return 0; }
    virtual void AddStream(void* streamBuilder) {}
    bool EndChildElement(const wchar_t* name, void* child, bool* done);
};

}

// FUNCTION: 0x0057F910
bool GraphicsStructures::MeshChunkXMLBuilder::EndChildElement(const wchar_t* name, void* child, bool* done)
{
    if (_wcsicmp(name, L"Data") == 0) {
        void* streamBuilder = child ? (void*)((char*)child - 8) : 0;
        if (*((char*)streamBuilder + 0x59) == 0) {
            MeshChunkXMLBuilder* self = (MeshChunkXMLBuilder*)((char*)this - 8);
            self->AddStream(streamBuilder);
            *done = false;
        } else {
            *done = true;
        }
        return true;
    }
    return false;
}
