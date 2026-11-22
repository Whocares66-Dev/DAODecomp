#include "std/basic_ofstream.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    void CloseMeshXml(void* stream);
};
}

// FUNCTION: 0x00579300
void GraphicsStructures::GraphicsStructuresManager::CloseMeshXml(void* stream)
{
    std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >* s = (std::basic_ofstream<wchar_t, std::char_traits<wchar_t> >*)stream;
    if (s != 0) {
        std::operator<<(*s, L"</ModelMeshData>");
        s->close();
        delete s;
    }
}

