class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int data[3]; GRefCountBaseImpl(); };
struct GASValue { int data[3]; void FUN_00980E00(int value, int flag) throw(); };
class GASValueProperty : public GRefCountBaseImpl { public: virtual ~GASValueProperty(); GASValue value1; GASValue value2; GASValueProperty(int* param1, int* param2); };
// Initializes the reference-counted property and its two values.
// FUNCTION: 0x00982E60
GASValueProperty::GASValueProperty(int* param1, int* param2) {
 value1.FUN_00980E00((int)param1, 0);
 value2.FUN_00980E00((int)param2, 0);
}

