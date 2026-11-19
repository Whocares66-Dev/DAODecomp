namespace GraphicsStructures {

class ObjectNode {
public:
    int pad[0x180 / 4];
    void* GetExportValue(int id, unsigned char *found);
};

class ObjectNodeVFXMesh : public ObjectNode {
public:
    int pad1[(0x1d0 - 0x180) / 4];
    int field1D0;
    void* GetExportValue(int type, unsigned char *found);
};

// FUNCTION: 0x00559FC0
void* ObjectNodeVFXMesh::GetExportValue(int type, unsigned char *found)
{
    if (found != 0) {
        *found = 0;
    }
    if (type == 0x24) {
        return &this->field1D0;
    }
    return ObjectNode::GetExportValue(type, found);
}

}
