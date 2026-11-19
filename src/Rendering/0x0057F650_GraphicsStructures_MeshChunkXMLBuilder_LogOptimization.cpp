extern "C" int __cdecl _wprintf(const wchar_t* format, ...);

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    int pad0[6];     // +0x00 .. +0x17
    void* meshChunk; // +0x18
    int pad1[21];    // +0x1C .. +0x6F
    int optimizationMode; // +0x70
    bool LogOptimization();
};

}

// FUNCTION: 0x0057F650
bool GraphicsStructures::MeshChunkXMLBuilder::LogOptimization()
{
    int mode = optimizationMode;
    if (mode == 0) {
        _wprintf(L"No mesh optimization performed.\n");
        return true;
    }
    if (mode == 1) {
        _wprintf(L"Performing index-buffer optimization.\n");
        return true;
    }
    if (mode == 2) {
        _wprintf(L"Performing vertex- and index-buffer optimization.\n");
    }
    return true;
}
