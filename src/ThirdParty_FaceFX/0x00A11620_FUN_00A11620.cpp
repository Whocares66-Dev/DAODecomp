class FxArchive;

namespace OC3Ent { namespace Face {

void* FxAlloc(unsigned size);
void FxFree(void* ptr, unsigned size);

class FxName {
public:
    struct Entry;
    Entry** name;

    FxName();
    FxName(const char*);
    FxName(const FxName&);
    ~FxName();
};

template<class T>
class FxArray {
public:
    T* data;
    unsigned capacity, size;

    ~FxArray();
    void FUN_00A08E60(FxArchive*);
};

class FxString : public FxArray<char> {
public:
    __forceinline unsigned Length() const { return size; }
    __forceinline void Terminate(char* buffer) const { buffer[Length()] = '\0'; }
    __forceinline FxString() {
        data = 0;
        capacity = 0;
        size = 0;
    }
};

class FxFaceGraphNode;

} }

using OC3Ent::Face::FxName;
using OC3Ent::Face::FxFaceGraphNode;

class FxItem {
public:
    const FxName& GetName() const;
    unsigned GetDword_0x10() const;
    FxFaceGraphNode* FUN_00A0DB90();
};

namespace OC3Ent { namespace Face {
class FxFaceGraphNode {
public:
    virtual FxItem* GetType();
    virtual void vf04();
    virtual void vf08();
    virtual void Serialize(FxArchive*);
};
} }

class FxArchive {
public:
    int unk0;
    int mode;
    char pad8[8];
    unsigned version;

    __forceinline bool IsReading() const {
        if (mode == 0) return true;
        if (mode == 1) return true;
        return false;
    }

    unsigned GetDword_0x10() const;
    FxArchive* FUN_00A0E350(unsigned*);
    FxFaceGraphNode* FUN_00A0E200(unsigned);
    unsigned FUN_00A0E220(FxFaceGraphNode*);
    unsigned FUN_00A0E590(FxFaceGraphNode*, unsigned);
};

FxArchive* FUN_00A09630(FxArchive*, FxName*);
FxItem* FUN_00A0DBC0(FxName*);

// Serializes a node pointer using its archive index and type name.
// FUNCTION: 0x00A11620
FxArchive* FUN_00A11620(FxArchive* ar, FxFaceGraphNode** node) {
    using namespace OC3Ent::Face;
    if (ar->IsReading()) {
        unsigned index = -1;
        ar->FUN_00A0E350(&index);
        if (index != -1) {
            FxFaceGraphNode* found = ar->FUN_00A0E200(index);
            if (found) {
                *node = found;
                return ar;
            }

            FxItem* item;
            if (ar->GetDword_0x10() >= 0x640) {
                FxName name;
                FUN_00A09630(ar, &name);
                item = FUN_00A0DBC0(&name);
            } else {
                FxString text;
                text.FUN_00A08E60(ar);
                char* str = text.data;
                if (!str) {
                    str = static_cast<char*>(FxAlloc(16));
                    unsigned oldCapacity = text.capacity;
                    text.data = str;
                    text.capacity = 16;
                    text.size = 0;
                    FxFree(0, oldCapacity);
                }
                text.Terminate(str);
                FxName name(str);
                item = FUN_00A0DBC0(&name);
            }

            unsigned version;
            ar->FUN_00A0E350(&version);
            if (item) {
                FxFaceGraphNode* obj = item->FUN_00A0DB90();
                if (obj) {
                    obj->Serialize(ar);
                    *node = obj;
                    ar->FUN_00A0E590(obj, index);
                }
            }
        } else {
            *node = 0;
        }
    } else {
        if (*node) {
            bool missing = ar->FUN_00A0E220(*node) == -1;
            unsigned index = ar->FUN_00A0E590(*node, -1);
            ar->FUN_00A0E350(&index);
            if (missing) {
                FxName name((*node)->GetType()->GetName());
                unsigned version = (*node)->GetType()->GetDword_0x10();
                FUN_00A09630(ar, &name)->FUN_00A0E350(&version);
                (*node)->Serialize(ar);
            }
        } else {
            unsigned index = -1;
            ar->FUN_00A0E350(&index);
        }
    }
    return ar;
}
