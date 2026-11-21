class GFxASCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(int,int,int,int);
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
 virtual int v23();
 void FUN_0091FD60(int,int,int,int);
};
// Forwards the enclosing character's slot-23 result and the last three arguments to interface slot 4.
// FUNCTION: 0x0091FD60
void GFxASCharacter::FUN_0091FD60(int a, int b, volatile int c, volatile int d) {
 int dd=d; int cc=c;
 v4(((GFxASCharacter*)((char*)this - 0x6c))->v23(),b,cc,dd);
}
