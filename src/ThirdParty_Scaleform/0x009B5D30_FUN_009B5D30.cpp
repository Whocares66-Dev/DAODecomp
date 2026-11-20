struct Inner { void FUN_00980930(); };
struct Outer { int pad[139]; Inner inner; void FUN_009B5C80(); Outer* FUN_009B5D30(); };
// Cleans up the embedded object at +0x22C, then this object, and returns this.
// FUNCTION: 0x009B5D30
Outer* Outer::FUN_009B5D30() { inner.FUN_00980930(); FUN_009B5C80(); return this; }
