struct Target { void FUN_00433800(); };
struct Object { int pad; Target target; };
struct Holder { Object* next; };
struct Inner { int pad[31]; Holder* value; };
struct Outer { int pad; Inner* value; void FUN_00433870(int); };
// FUNCTION: 0x00433870
void Outer::FUN_00433870(int) { value->value->next->target.FUN_00433800(); }
