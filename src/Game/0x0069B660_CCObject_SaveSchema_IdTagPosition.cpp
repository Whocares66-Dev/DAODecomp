namespace Gff4 {
struct TypeWord {
    int v;
    TypeWord(int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class CGameObject {
public:
    static void __cdecl DefineObjectIdField(void* saveTemplate, int arg2);
};

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
};

// FUNCTION: 0x0069B660
void __cdecl CCObject::SaveSchema_IdTagPosition(void* builder, int arg2)
{
    CGameObject::DefineObjectIdField(builder, arg2);
    ((Gff4::Template*)builder)->AddField(0x3f5e, Gff4::TypeWord(0xe));
    ((Gff4::Template*)builder)->AddField(4, Gff4::TypeWord(0xa));
}
