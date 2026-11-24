#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"

namespace GraphicsStructures {
class XMLToGff4Converter {
public:
    bool BuildMMH(unsigned char** outData, int* outSize, unsigned int platform);
    void DefineMMHTemplates(void* xmlNode, Gff4::FlatFile* flatFile);
    void ReadXMLModelNodes(void** nodeRef, Gff4::FlatRef* ref);
    void* root;
    int pad0[0x41];
    Gff4::FlatFile mmh;  // +0x108 (the constructor 0x005A60D0 builds it as an MMH file)
};
}

// FUNCTION: 0x005AB820
bool GraphicsStructures::XMLToGff4Converter::BuildMMH(unsigned char** outData, int* outSize, unsigned int platform)
{
    if (root == 0) {
        return false;
    }
    DefineMMHTemplates(root, &mmh);
    Gff4::FlatRef ref;
    mmh.GetRootRef(&ref);
    ReadXMLModelNodes((void**)root, &ref);
    mmh.BuildImage(platform, outData, outSize);
    return true;
}
