namespace OC3Ent { namespace Face {
struct FxName {
    int** name;
    static int** NullName;
    FxName();
};
}}
// FUNCTION: 0x00A08BA0
OC3Ent::Face::FxName::FxName() {
    name = 0;
    name = OC3Ent::Face::FxName::NullName;
    if (name) {
        ++*reinterpret_cast<int*>((char*)*name + 4);
    }
}
