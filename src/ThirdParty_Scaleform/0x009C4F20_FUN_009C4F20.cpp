#pragma pack(push, 4)
struct GASValue { unsigned char type; double number; int unkC; void FUN_00983360(); };
#pragma pack(pop)
struct Arg;
struct GMatrix2D { float data[6]; };
struct GASObject { bool FUN_00920270(Arg*, const char*, GASValue*); };
struct GASMatrixObject { char pad[0x10]; GASObject object; void FUN_009C4F20(Arg*, GMatrix2D*); };
double FUN_00920130(double);
// Copies matrix components to the object properties, converting translations.
// FUNCTION: 0x009C4F20
void GASMatrixObject::FUN_009C4F20(Arg* arg, GMatrix2D* matrix) {
 GASValue v;
 v.number = matrix->data[0]; v.type = 3;
 object.FUN_00920270(arg, "a", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[3]; v.type = 3;
 object.FUN_00920270(arg, "b", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[1]; v.type = 3;
 object.FUN_00920270(arg, "c", &v); if (v.type >= 5) v.FUN_00983360();
 v.number = matrix->data[4]; v.type = 3;
 object.FUN_00920270(arg, "d", &v); if (v.type >= 5) v.FUN_00983360();
 v.type = 3; v.number = FUN_00920130(matrix->data[2]);
 object.FUN_00920270(arg, "tx", &v); if (v.type >= 5) v.FUN_00983360();
 v.type = 3; v.number = FUN_00920130(matrix->data[5]);
 object.FUN_00920270(arg, "ty", &v); if (v.type >= 5) v.FUN_00983360();
}
