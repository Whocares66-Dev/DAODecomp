#include <string.h>
class GFxConstShapeNoStyles {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual int v17();
 char pad4[0x2c]; unsigned char* unk30;
 bool FUN_00947B00(GFxConstShapeNoStyles*);
 unsigned char FUN_00948B90(GFxConstShapeNoStyles*);
};
unsigned FUN_00945A50(const unsigned char*);
// Compares shape data, delegating styled shapes to the other comparison.
// FUNCTION: 0x00948B90
unsigned char GFxConstShapeNoStyles::FUN_00948B90(GFxConstShapeNoStyles* other) {
 if (!other->v17()) {
 unsigned char* a = unk30;
 unsigned len = FUN_00945A50(a);
 unsigned char* b = other->unk30;
 if (len != FUN_00945A50(b)) return false;
 if (memcmp(a,b,len)) return 0; return 1;
 }
 return FUN_00947B00(other);
}


