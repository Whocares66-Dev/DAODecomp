// Candidate for 0x00A582E0 CGameObject::DefineObjectIdField. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
    struct FieldId {
        unsigned int value;
        FieldId(unsigned int v) : value(v) {}
        FieldId(const FieldId& o) : value(o.value) {}
    };
    class Template {
    public:
        void AddField(unsigned int typeWord, FieldId id);
    };
}

class CGameObject {
public:
    static void DefineObjectIdField(void* saveTemplate);
};

// FUNCTION: 0x00A582E0
void CGameObject::DefineObjectIdField(void* saveTemplate) {
    ((Gff4::Template*)saveTemplate)->AddField(0x17, Gff4::FieldId(5));
}
