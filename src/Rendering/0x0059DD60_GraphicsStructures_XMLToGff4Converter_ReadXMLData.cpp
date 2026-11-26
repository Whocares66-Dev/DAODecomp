#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"

namespace std {
template<> inline __declspec(noinline) void vector<GraphicsStructures::StreamData*>::push_back(GraphicsStructures::StreamData* const& _Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}
}

// FUNCTION: 0x0059DD60
void GraphicsStructures::XMLToGff4Converter::ReadXMLData(void* node, void* out)
{
    StreamData* stream = ReadXMLStreamData(node);
    if (stream != 0) {
        PopNodeType();
        if (GetCurrentNodeType() == 10) {
            StoreSpawnVolumeData(stream, out);
            delete stream;
        } else {
            v0a8.push_back(stream);
        }
        PushNodeType(ECBase::ECString(L"Data"));
    }
}
