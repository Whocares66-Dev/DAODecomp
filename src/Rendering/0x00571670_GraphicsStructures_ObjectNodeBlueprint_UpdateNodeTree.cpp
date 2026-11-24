#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x00571670
bool GraphicsStructures::ObjectNodeBlueprint::UpdateNodeTree(ObjectNode* node, char** a, Object* b, ObjectBlueprint* c, int* d)
{
    bool result = *GetAddress_0xC0() == *node->blueprint->GetAddress_0xC0();
    unsigned ni = 0;
    unsigned bi = 0;
    unsigned nodeCount = node->children.size();
    ObjectNodeBlueprint** first = children.RawFirst();
    unsigned bpCount;
    if (!first) bpCount = 0;
    else {
        ObjectNodeBlueprint** last = children.RawLast();
        __assume(first <= last);
        bpCount = unsigned(last - first);
    }
    if (physicsDescription) node->blueprint = this;
    while (bi < bpCount) {
        if (ni >= nodeCount) break;
        if (!children[bi]->vf34()) { ++bi; continue; }
        {
            if (node->children[ni]->blueprint->vf34()) {
                result &= children[bi]->UpdateNodeTree(node->children[ni], a, b, c, d);
                ++bi;
            }
            ++ni;
        }
    }
    for (unsigned i = 0; i < bpCount; ++i) {
        if (!children[i]->vf34()) {
            int count = 0;
            node->AddChild(children[i]->Instantiate(a, &count, b, 0, c, d));
        }
    }
    return result;
}
