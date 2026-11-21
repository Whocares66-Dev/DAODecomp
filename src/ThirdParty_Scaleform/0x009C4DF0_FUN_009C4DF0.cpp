#pragma pack(push, 4)
struct GASValue { unsigned char type; double number; int unkC; void FUN_00983360(); };
#pragma pack(pop)
struct Arg;
struct Input { char pad[0x78]; Arg* unk78; };
struct GMatrix2D { float data[6]; };
struct GASObject { bool FUN_00920270(Arg**, const char*, GASValue*); };
struct GASMatrixObject { char pad[0x10]; GASObject object; void FUN_009C4DF0(Input*, GMatrix2D*); };
// Copies the six matrix components to the object properties.
// FUNCTION: 0x009C4DF0
void GASMatrixObject::FUN_009C4DF0(Input* input, GMatrix2D* matrix) {
 GASValue v;
 v.number = matrix->data[0]; v.type = 3;
 object.FUN_00920270(&input->unk78, "a", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[3]; v.type = 3;
 object.FUN_00920270(&input->unk78, "b", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[1]; v.type = 3;
 object.FUN_00920270(&input->unk78, "c", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[4]; v.type = 3;
 object.FUN_00920270(&input->unk78, "d", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[2]; v.type = 3;
 object.FUN_00920270(&input->unk78, "tx", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[5]; v.type = 3;
 object.FUN_00920270(&input->unk78, "ty", &v); if (v.type >= 5) v.FUN_00983360();
}
