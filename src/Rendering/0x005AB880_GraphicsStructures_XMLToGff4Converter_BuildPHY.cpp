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
    bool BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform);
    void DefinePHYTemplates(void* flatFile);
    unsigned char ReadXMLPhysicsNodes(void* node, void* ref);
    void* root;
    int pad0[0x6d];
};
}

// FUNCTION: 0x005AB880
bool GraphicsStructures::XMLToGff4Converter::BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform)
{
    *hasPhysics = 0;
    if (root == 0) {
        return false;
    }
    void* fileRef = (char*)this + 0x1b4;
    DefinePHYTemplates(fileRef);
    void* refBuf[3];
    ((Gff4::FlatFile*)fileRef)->GetRootRef(&refBuf[0]);
    unsigned char r = ReadXMLPhysicsNodes(root, &refBuf[0]);
    *hasPhysics = r;
    ((Gff4::File*)fileRef)->BuildImage(platform, outData, outSize);
    return true;
}
