struct FUN_00922D90_Fields {
    int unk00;
    int unk04;
    int unk08;
};

struct FUN_00922D90_Object {
    int pad0[2];
    int unk08;
    int unk0C;
    int unk10;

    bool Equals(const FUN_00922D90_Fields& other) const;
};

// FUNCTION: 0x00922D90
bool FUN_00922D90_Object::Equals(const FUN_00922D90_Fields& other) const {
    return unk08 == other.unk00 && unk0C == other.unk04 && unk10 == other.unk08;
}
