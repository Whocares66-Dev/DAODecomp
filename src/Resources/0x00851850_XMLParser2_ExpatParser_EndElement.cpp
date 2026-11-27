#include "XMLParser2/ExpatParser.h"
#include "ECBase/ECString.h"
#include "XMLParser3000/XMLNodeBuilder.h"

// FUNCTION: 0x00851850
void XMLParser2::ExpatParser::EndElement(const wchar_t* name)
{
    // EndElement and EndChildElement use the XMLNodeBuilder slots at +0x14 and +0x0C.
    typedef XMLParser3000::XMLNodeBuilder Node;
    Node* builder = reinterpret_cast<Node*>(builderStack.Back());
    if (builder == 0) {
        builderStack.pop_back();
        return;
    }
    builder->EndElement(name);
    builderStack.pop_back();
    bool handled = false;
    unsigned char allDestroy = 1;
    for (int i = (int)builderStack.size() - 1; i >= 0 && !handled; --i) {
        Node* parent = reinterpret_cast<Node*>(builderStack[i]);
        bool destroy = false;
        if (parent != 0) {
            handled = parent->EndChildElement(name, builder, &destroy);
        } else {
            handled = true;
        }
        allDestroy = (allDestroy && destroy) ? 1 : 0;
    }
    if (allDestroy == 1) {
        delete builder;
    }
    if (!handled) {
        ECBase::ECString msg(L"XML file contains an orphaned node:");
        msg.append(name);
    }
}
