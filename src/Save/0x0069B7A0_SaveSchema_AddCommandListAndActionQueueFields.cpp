namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

namespace Command {
int __cdecl BuildSaveTemplate(void* builder);
}

namespace CurrentActionQueue {
int __cdecl BuildSaveTemplate(void* builder);
}

class SaveSchema {
public:
    static void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
};

// FUNCTION: 0x0069B7A0
void __cdecl SaveSchema::AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg)
{
    unsigned int v = Command::BuildSaveTemplate(arg);
    builder->AddField(0x4151, Gff4::TypeWord(v | 0xc0000000));
    v = CurrentActionQueue::BuildSaveTemplate(arg);
    builder->AddField(0x4164, Gff4::TypeWord(v | 0x40000000));
}
