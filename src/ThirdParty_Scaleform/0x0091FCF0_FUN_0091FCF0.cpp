class GMatrix2D { public: float m[6]; void SetIdentity(); };
class GFxASCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void vfunction11(void*, GMatrix2D*);
 void* FUN_0091FCF0(void*);
};
// Applies an identity matrix through the character's virtual method and returns the argument.
// FUNCTION: 0x0091FCF0
void* GFxASCharacter::FUN_0091FCF0(void* arg) {
 GMatrix2D matrix;
 matrix.SetIdentity();
 vfunction11(arg, &matrix);
 return arg;
}
