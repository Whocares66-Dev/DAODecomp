#include <string.h>
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* p[4];
};
}

namespace Gff4 {
struct FieldType {
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    unsigned int templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    Template(int k) : fields((memset(&templateId, 0, 16), 0)) { templateId = k; }
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); }
    void AddField(unsigned int id, FieldType typeWord);
};

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

namespace CGameObject { void __cdecl DefineObjectIdField(void* saveTemplate, void* registry); }
namespace SaveSchema { unsigned int __cdecl MakeCRL1Template(void* registry); }
namespace PlotManager { unsigned int __cdecl BuildSaveTemplate(void* registry); }
namespace Inventory { void __cdecl SaveSchema(Gff4::Template* schema, void* arg2); }

class CCParty {
public:
    static int DefineSaveStruct(Gff4::RootedFile* param_1);
};

// FUNCTION: 0x006379B0
int CCParty::DefineSaveStruct(Gff4::RootedFile* param_1)
{
    Gff4::Template t8(0x59545250);
    CGameObject::DefineObjectIdField(&t8, param_1);
    t8.AddFieldInline(0x3f4c, SaveSchema::MakeCRL1Template(param_1) | 0xc0000000);
    unsigned int v;
    v = PlotManager::BuildSaveTemplate(param_1);
    t8.AddFieldInline(0x4010, v | 0x40000000);
    t8.AddFieldInline(0x4077, 0x80000004);
    Inventory::SaveSchema(&t8, param_1);
    t8.AddFieldInline(0x3f96, 4);
    t8.AddFieldInline(0x3f8e, 4);
    t8.AddFieldInline(0x3fa3, 0);
    t8.AddFieldInline(0x3fa4, 0);
    t8.AddFieldInline(0x3fa5, 0);
    t8.AddFieldInline(0x3fa6, 0);
    t8.AddFieldInline(0x3fb6, 8);
    t8.AddFieldInline(0x3f92, 4);
    t8.AddFieldInline(0x3fab, 0);

    Gff4::Template tB(0x56525041);
    tB.AddFieldInline(0x3f94, 4);
    tB.AddFieldInline(0x3f95, 5);
    tB.AddFieldInline(0x3fa9, 0x11);
    v = param_1->AddTemplate(&tB);
    t8.AddFieldInline(0x3f93, v | 0xc0000000);

    Gff4::Template tA(0x54495450);
    tA.AddFieldInline(0x3f9c, 4);
    tA.AddFieldInline(0x3f9d, 4);
    tA.AddFieldInline(0x3f9e, 4);
    tA.AddFieldInline(0x3f9f, 4);
    v = param_1->AddTemplate(&tA);
    t8.AddFieldInline(0x3fa0, v | 0xc0000000);

    Gff4::Template tC(0x494e5450);
    tC.AddFieldInline(0x3fa1, 4);
    v = param_1->AddTemplate(&tC);
    t8.AddFieldInline(0x3fa2, v | 0xc0000000);

    return param_1->AddTemplate(&t8);
}

