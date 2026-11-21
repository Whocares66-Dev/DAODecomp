#include <vector>
#include <string>

namespace std {
template<> wstring& wstring::operator=(const wstring& other);
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    bool operator==(const ECString& other);
};

template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline T& At(unsigned index) {
        if (index < this->size())
            return (*this)[index];
        return s_default;
    }
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    char pad0[0xc0];
    ECBase::ECString name;
    char padDC[0x1c];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeMeshBlueprint();
    char pad108[0xc8];
};

class PHYToBlueprintBuilder {
public:
    char pad0[0xc];
    std::vector<ObjectNodeBlueprint*> list;
    void BeginNode(const ECBase::ECString& name);
};
}

// FUNCTION: 0x005B01F0
void GraphicsStructures::PHYToBlueprintBuilder::BeginNode(const ECBase::ECString& name)
{
    ObjectNodeBlueprint* parent = *list.rbegin();
    if (parent) {
        if (parent->name == name)
            return;
        unsigned count = parent->children.size();
        for (unsigned i = 0; i < count; ++i) {
            if (parent->children.At(i)->name == name) {
                list.push_back(parent->children.At(i));
                return;
            }
        }
    }

    ObjectNodeMeshBlueprint* node = new ObjectNodeMeshBlueprint();
    node->name.text = name.text;
    if (parent)
        parent->children.push_back(node);
    list.push_back(node);
}
