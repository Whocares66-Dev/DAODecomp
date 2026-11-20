struct Argument { char pad[0x78]; };
struct Value {
 unsigned char type, pad1, pad2, pad3; int rest1, rest2, rest3;

 void FUN_00983360();
 double FUN_00983A20(Argument*);
};
struct ScaleformObject { bool FUN_00920370(Argument*, const char*, Value*); };
struct FUN_009A6860_Class {
 char pad[0x10]; ScaleformObject object;
 void FUN_009A6860(Argument*, double*);
};
// Reads position and size values and converts them to rectangle coordinates.
// FUNCTION: 0x009A6860
void FUN_009A6860_Class::FUN_009A6860(Argument* arg, double* out) {
 Value values[4];
 values[0].type = 0; values[1].type = 0; values[2].type = 0; values[3].type = 0;
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "x", &values[0]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "y", &values[1]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "width", &values[2]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "height", &values[3]);
 volatile double w = values[2].FUN_00983A20(arg);
 double h = values[3].FUN_00983A20(arg);
 double x = values[0].FUN_00983A20(arg);
 double y = values[1].FUN_00983A20(arg);
 out[0] = x; out[1] = y; out[2] = w + x; out[3] = y + h;
 Value* p = values + 4; for (int i = 3; i >= 0; --i) { --p; if (p->type >= 5) p->FUN_00983360(); }
}





