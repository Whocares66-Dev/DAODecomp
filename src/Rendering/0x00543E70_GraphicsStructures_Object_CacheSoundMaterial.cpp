namespace GraphicsStructures {

struct ObjectNodeBlueprint {
    char pad0[0x108];
    unsigned char soundMaterial;
};

struct ObjectNode {
    char pad0[0x170];
    ObjectNode* parent;
    ObjectNodeBlueprint* blueprint;
    inline ObjectNode* GetRoot() {
        ObjectNode* n = this;
        while (n->parent) n = n->parent;
        return n;
    }
};

class Object {
public:
    void CacheSoundMaterial();
private:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
    int pad1[(0x2F0 - 0x5C) / 4];
    int soundMaterial;
};
}

// FUNCTION: 0x00543E70
void GraphicsStructures::Object::CacheSoundMaterial()
{
    unsigned char bl = 0;
    if (rootNode != 0) {
        ObjectNode* node = rootNode->GetRoot();
        if (node->blueprint != 0) {
            bl = node->blueprint->soundMaterial;
        }
        soundMaterial = bl;
    }
}
