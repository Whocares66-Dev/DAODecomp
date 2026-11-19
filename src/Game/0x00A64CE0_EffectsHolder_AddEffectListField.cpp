namespace Gff4 {
struct TypeWord {
    unsigned int bits;
    TypeWord(unsigned int b) : bits(b) {}
    TypeWord(const TypeWord& o) : bits(o.bits) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

namespace CGameEffect {
unsigned int __cdecl DefineSaveStruct(void* templateSet);
}

class EffectsHolder {
public:
    static void __cdecl AddEffectListField(void* unused, void* builder);
};

// FUNCTION: 0x00A64CE0
void __cdecl EffectsHolder::AddEffectListField(void* unused, void* builder)
{
    unsigned int v = CGameEffect::DefineSaveStruct(builder);
    ((Gff4::Template*)unused)->AddField(0x40ef, Gff4::TypeWord(v | 0xc0000000));
}
