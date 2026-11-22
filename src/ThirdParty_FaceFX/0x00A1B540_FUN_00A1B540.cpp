namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned size);
void __cdecl FxFree(void* memory, unsigned size);

struct FxString {
    char* data;
    unsigned capacity;
    unsigned length;

    __forceinline const char* c_str() {
        if (!data) {
            char* buffer = static_cast<char*>(FxAlloc(16));
            char* oldBuffer = data;
            data = buffer;
            unsigned oldCapacity = capacity;
            static_cast<volatile unsigned&>(capacity) = 16;
            static_cast<volatile unsigned&>(length) = 0;
            FxFree(oldBuffer, oldCapacity);
        }
        data[length] = '\0';
        return data;
    }
};

class FxName {
public:
    FxString& GetAsString();
    void* unk0;
};

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    __forceinline const T& operator[](unsigned index) const { return data[index]; }
    void FUN_00A0E430(T const& value);
};

class FxFaceGraphNode;
class FxObject {
public:
    virtual ~FxObject();
};
class FxNamedObject : public FxObject {
public:
    FxName name;
};

class FxFaceGraphNodeLink : public FxObject {
public:
    unsigned unk04;
    FxName unk08;
    FxFaceGraphNode* node;
    FxName unk10;
    unsigned unk14;
    FxArray<float> parameters;
};

class FxFaceGraphNode : public FxNamedObject {
public:
    char pad08[0x14];
    FxArray<FxFaceGraphNodeLink> links;
};
} }

using namespace OC3Ent::Face;

class FaceHash {
public:
    bool FUN_00A16010(const char* name, unsigned* index);
    bool FUN_00A1A9C0(const char* name);
};

struct FUN_00A1BE10_Type {
    void FUN_00A1B540(FxFaceGraphNode* node, FxArray<FxFaceGraphNode*>* array, FaceHash* hash);
};

// Appends each unseen node after its input nodes, recording its array index by name.
// FUNCTION: 0x00A1B540
void FUN_00A1BE10_Type::FUN_00A1B540(FxFaceGraphNode* node, FxArray<FxFaceGraphNode*>* array, FaceHash* hash) {
    FxFaceGraphNode* current = node;
    FxName* name = &current->name;
    if (!hash->FUN_00A1A9C0(name->GetAsString().c_str())) {
        unsigned count = current->links.size;
        if (count > 0) {
            __assume(count > 0);
            for (unsigned i = 0; i < count; ++i) {
                FUN_00A1B540(current->links[i].node, array, hash);
            }
            array->FUN_00A0E430(node);
            unsigned& index = reinterpret_cast<unsigned&>(node);
            index = array->size - 1;
            hash->FUN_00A16010(name->GetAsString().c_str(), &index);
        } else {
            array->FUN_00A0E430(node);
            unsigned& index = reinterpret_cast<unsigned&>(node);
            index = array->size - 1;
            hash->FUN_00A16010(name->GetAsString().c_str(), &index);
        }
    }
}
