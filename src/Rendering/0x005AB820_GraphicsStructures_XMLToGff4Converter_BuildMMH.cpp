namespace Gff4 {
class FlatFile {
public:
    void* GetRootRef(void* out);
};
class File {
public:
    void BuildImage(unsigned int platform, unsigned char** outData, int* outSize);
};
}

namespace GraphicsStructures {
class XMLToGff4Converter {
public:
    bool BuildMMH(unsigned char** outData, int* outSize, unsigned int platform);
    void DefineMMHTemplates(void* xmlNode, void* flatFile);
    void ReadXMLModelNodes(void** nodeRef, void* ref);
    void* root;
    int pad0[0x41];
};
}

// FUNCTION: 0x005AB820
bool GraphicsStructures::XMLToGff4Converter::BuildMMH(unsigned char** outData, int* outSize, unsigned int platform)
{
    if (root == 0) {
        return false;
    }
    void* fileRef = (char*)this + 0x108;
    DefineMMHTemplates(root, fileRef);
    void* refBuf[3];
    ((Gff4::FlatFile*)fileRef)->GetRootRef(&refBuf[0]);
    ReadXMLModelNodes((void**)root, &refBuf[0]);
    ((Gff4::File*)fileRef)->BuildImage(platform, outData, outSize);
    return true;
}
