namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[5];      // +0x00 .. +0x13
    int childBegin;   // +0x14
    int childEnd;     // +0x18
    int GetChildCount();
};
}

// FUNCTION: 0x0055E140
int GraphicsStructures::ObjectNode::GetChildCount()
{
    int begin = childBegin;
    if (begin == 0) {
        return 0;
    }
    return (childEnd - begin) >> 2;
}
