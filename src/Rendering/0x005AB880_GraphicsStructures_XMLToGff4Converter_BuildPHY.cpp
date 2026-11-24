#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"

namespace GraphicsStructures {
class XMLToGff4Converter {
public:
    bool BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform);
    void DefinePHYTemplates(Gff4::FlatFile* flatFile);
    unsigned char ReadXMLPhysicsNodes(void* node, Gff4::FlatRef* ref);
    void* root;
    int pad0[0x6c];
    Gff4::FlatFile phy;  // +0x1B4 (the constructor 0x005A60D0 builds it as a PHY file)
};
}

// FUNCTION: 0x005AB880
bool GraphicsStructures::XMLToGff4Converter::BuildPHY(unsigned char** outData, int* outSize, unsigned char* hasPhysics, unsigned int platform)
{
    *hasPhysics = 0;
    if (root == 0) {
        return false;
    }
    DefinePHYTemplates(&phy);
    Gff4::FlatRef ref;
    phy.GetRootRef(&ref);
    unsigned char r = ReadXMLPhysicsNodes(root, &ref);
    *hasPhysics = r;
    phy.BuildImage(platform, outData, outSize);
    return true;
}
