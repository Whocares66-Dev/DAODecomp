namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* begin();
};
}

namespace Graphics {
class MaterialState;
class MaterialPass;
class MaterialTechnique;

class StateBlockRef {
public:
    int count;
    MaterialState* GetDword_0x0();
};

struct PassEntry {
    MaterialPass* pass;
    MaterialState* state;
    int unk8;
};

class MaterialState {
public:
    void Clone(void* out);
};

class MaterialPass {
public:
    StateBlockRef* GetStateBlockRef();
};

class MaterialTechnique {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual std::vector<MaterialPass*>* GetPasses();
};

class MaterialSemantic {
public:
    MaterialTechnique* GetTechnique();
};

class MaterialPassStateArray {
public:
    PassEntry* data;
    unsigned int count;
    void Clear();
    void Resize(unsigned int count);
};

class MaterialStateOverride {
public:
    int mode;
    int unk4;
    struct StatePair { int a; int b; };
    StatePair* statesFirst;
    StatePair* statesLast;
    int unk10;
    void* builtForTechnique;
    SmartData::Attribute* instance;
    int unk1C;
    MaterialPassStateArray passBindings;
    static PassEntry s_defaultEntry;
    void ApplyToPass(PassEntry* entry);
    __forceinline unsigned int StatesSize() const { if (statesFirst == 0) return 0; return (unsigned int)(statesLast - statesFirst); }
    void Rebuild();
};
}

// FUNCTION: 0x004F53F0
void Graphics::MaterialStateOverride::Rebuild()
{
    if (instance && StatesSize()) {
        MaterialSemantic* sem = (MaterialSemantic*)instance->Get();
        builtForTechnique = sem;
        if (sem) {
            MaterialTechnique* tech = sem->GetTechnique();
            std::vector<MaterialPass*>* list = tech->GetPasses();
            unsigned int count;
            if (list->first == 0) {
                count = 0;
            } else {
                count = ((int)list->last - (int)list->first) >> 2;
            }
            MaterialPass** pv = list->begin();
            if (count > 1) {
                count = 1;
            }
            MaterialPassStateArray* pb = &passBindings;
            pb->Clear();
            pb->Resize(count);
            {
                for (unsigned int i = 0; i < count; i = i + 1) {
                    PassEntry* e = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                    e->pass = pv[i];
                    StateBlockRef* r = pv[i]->GetStateBlockRef();
                    if (r->count != 0) {
                        PassEntry* e2 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        r->GetDword_0x0()->Clone(&e2->state);
                        PassEntry* e3 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        ApplyToPass(e3);
                    }
                }
            }
        }
    }
}
