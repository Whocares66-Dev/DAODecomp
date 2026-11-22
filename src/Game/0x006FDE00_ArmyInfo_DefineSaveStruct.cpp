#include <string.h>
#define vector RootedVector
#include "Gff4/RootedFile.h"
#undef vector
#include <vector>
// The verified vector specialization omits the legacy cleanup entry point.
#define end end; void _Tidy() throw()
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int k)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0)
{
    templateId = k;
}

struct SaveTemplate : Gff4::Template {
    Gff4::Template* get() { return this; }
    SaveTemplate(unsigned int k) : Gff4::Template(k) {}
    ~SaveTemplate() throw() { fields._Tidy(); }
};

struct FieldArgument {
    unsigned int value;
    FieldArgument(unsigned int v) : value(v) {}
    FieldArgument(const FieldArgument& o) : value(o.value) {}
};

__forceinline void AddFieldInline(SaveTemplate& local, unsigned int id, unsigned int v)
{
    Gff4::Template& t = *local.get();
    typedef void (Gff4::Template::*NativeAddField)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*CopyAddField)(unsigned int, FieldArgument);
    (t.*reinterpret_cast<CopyAddField>(static_cast<NativeAddField>(&Gff4::Template::AddField)))(id, FieldArgument(v));
}

class ArmyInfo {
public:
    static void* DefineSaveStruct(void* a);
};

// FUNCTION: 0x006FDE00
void* ArmyInfo::DefineSaveStruct(void* a)
{
    SaveTemplate local(0x49415450);
    AddFieldInline(local, 0x41cc, 2);
    AddFieldInline(local, 0x41cd, 2);
    AddFieldInline(local, 0x41ce, 5);
    AddFieldInline(local, 0x41cf, 1);
    return (void*)((Gff4::RootedFile*)a)->AddTemplate(&local);
}
