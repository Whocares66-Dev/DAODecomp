struct ScaleformObject { int value; int FUN_00984D90(const ScaleformObject*); };
struct Unnamed00984DB0 { bool FUN_00984DB0(const Unnamed00984DB0&); };
struct FUN_00985930_Type { bool FUN_00985930(const FUN_00985930_Type&) const; };
struct FUN_0091FB50_type {
 char pad0[16]; ScaleformObject unk10, unk14; Unnamed00984DB0* unk18; FUN_00985930_Type* unk1C;
 int unk20; unsigned short unk24, unk26; unsigned char unk28, unk29; unsigned short unk2A;
 bool Test() const;
 int FUN_00985BA0(const FUN_0091FB50_type& other);
};
// Compares the fields and optional referenced objects.
// FUNCTION: 0x00985BA0
int FUN_0091FB50_type::FUN_00985BA0(const FUN_0091FB50_type& other) {
 unsigned short y = other.unk2A; unsigned short x = unk2A;
 if (x != y || unk28 != other.unk28 || unk20 != other.unk20 || unk26 != other.unk26) return false;
 unsigned char a = (x >> 2) & 1, b = (y >> 2) & 1;
 if (a != b) return false;
 if (a && unk10.FUN_00984D90(&other.unk10)) return false;
 if (unk24 != other.unk24) return false;
 a = (unk2A >> 11) & 1; b = (other.unk2A >> 11) & 1;
 if (a != b) return false;
 if (a && unk1C != other.unk1C && (!unk1C || !other.unk1C || !unk1C->FUN_00985930(*other.unk1C))) return false;
 if (Test() != other.Test()) return false;
 if (Test() && unk14.FUN_00984D90(&other.unk14)) return false;
 Unnamed00984DB0* p = unk18;
 if ((p && other.unk18 && p->FUN_00984DB0(*other.unk18)) || p == other.unk18) return 1;
 
 return 0;
}



