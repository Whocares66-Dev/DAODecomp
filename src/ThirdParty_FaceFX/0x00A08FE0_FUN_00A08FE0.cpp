namespace OC3Ent { namespace Face {
struct FxString {
    char* data;
    unsigned capacity;
    unsigned length;
};
struct FxRefObject {
    virtual ~FxRefObject();
    unsigned refCount;
};
struct FxRefString : FxRefObject {
    FxString string;
};
struct FxName {
    mutable FxRefString** name;
    static const FxName NullName;
    bool FUN_00A08FE0(const char* text) const;
};
} }
bool __cdecl FUN_00A08DE0(unsigned int* value, const char* text);
// Compares this interned name with text, initializing an unset name to the shared null entry.
// FUNCTION: 0x00A08FE0
bool OC3Ent::Face::FxName::FUN_00A08FE0(const char* text) const
{
    FxRefString** value = name;
    if (!value) {
        FxRefString** replacement = NullName.name;
        if (name == value)
            name = replacement;
        value = replacement;
    }
    const char* argument = (const char* volatile&)text;
    FxRefString* entry = *(FxRefString* volatile*)value;
    return FUN_00A08DE0(reinterpret_cast<unsigned int*>(&entry->string), argument);
}
