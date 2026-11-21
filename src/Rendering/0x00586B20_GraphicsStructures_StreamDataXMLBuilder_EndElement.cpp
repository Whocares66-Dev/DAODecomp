#include <wchar.h>
#include "XMLParser3000/XMLNodeBuilder.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/XMLBuilder.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

}

namespace XMLParser3000 {

}

namespace GraphicsStructures {
class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void Finish();
    virtual void EndElement(const wchar_t* name);
};
}

// FUNCTION: 0x00586B20
void GraphicsStructures::StreamDataXMLBuilder::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Data") == 0) {
        Finish();
    }
}
