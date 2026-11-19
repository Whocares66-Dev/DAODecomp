namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class WorldDatabase {
public:
    class IdPool {
    public:
        static unsigned int DefineSaveStruct(void* registry);
    };
    static void DefineSaveStruct(Gff4::Template* templ, void* registry);
};

// FUNCTION: 0x004D6570
void WorldDatabase::DefineSaveStruct(Gff4::Template* templ, void* registry)
{
    unsigned int v = WorldDatabase::IdPool::DefineSaveStruct(registry);
    templ->AddField(0x4074, Gff4::FieldType(v | 0xc0000000));
}
