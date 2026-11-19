struct Ref {
    int value;
    int GetDword_0x0();
    bool IsSet() const { return value != 0; }
};

extern int g_emptyString;

namespace GraphicsStructures {
class Object {
public:
    const void* GetModelName();
private:
    int pad0[0x38 / 4];
    Ref blueprintRef;
};
}

// FUNCTION: 0x00542FC0
const void* GraphicsStructures::Object::GetModelName()
{
    if (blueprintRef.IsSet()) {
        int v = blueprintRef.GetDword_0x0();
        return (const void*)(v + 8);
    }
    return &g_emptyString;
}
