#include <windows.h>
#include <vector>

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[4];
    void* obj4;
    std::vector<void*> nodes8;
    __declspec(noalias) bool CreateElement(void* document, void* parent, void* name, void** outElement);
    bool SetAttribute(void* element, void* name, void* value);
    void PushNode(void* element);
    void BeginNode(ECBase::ECString* node);
};
}

// FUNCTION: 0x005AEAD0
void GraphicsStructures::PHYToXMLBuilder::BeginNode(ECBase::ECString* node)
{
    static void* s_Node = (void*)L"Node";
    static void* s_Name = (void*)L"Name";
    void* parent = *nodes8.rbegin();
    {
        IUnknown* element;
        CreateElement(obj4, parent, s_Node, (void**)&element);
        void* value;
        if (node->capacity18 >= 8) {
            value = node->data4;
        } else {
            value = &node->data4;
        }
        SetAttribute(element, s_Name, value);
        PushNode(element);
        element->Release();
    }
}

