template<class T> struct GRect { T x1,y1,x2,y2; };
class GMatrix2D { public: float m[6]; void SetIdentity(); void EncloseTransform(GRect<float>*, const GRect<float>*); };
class TransformNode { public:
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual void v29();
virtual void v30();
virtual void v31();
virtual void v32();
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void v39();
virtual void v40();
virtual void v41();
virtual void v42();
virtual void v43();
virtual void v44();
virtual void v45();
virtual void v46();
virtual void v47();
virtual void v48();
virtual void v49();
virtual void v50();
virtual GRect<float>* GetBounds(GRect<float>*);
void FUN_0097B090(GMatrix2D*);
};
__forceinline float GAbs(float x) { return x >= 0.0f ? x : -x; }
// Compares the transformed bounds of two nodes.
// FUNCTION: 0x00950B90
int __stdcall FUN_00950B90(TransformNode* a, TransformNode* b) {
 GMatrix2D m1, m2;
 m1.SetIdentity(); a->FUN_0097B090(&m1);
 m2.SetIdentity(); b->FUN_0097B090(&m2);
 GRect<float> r1, r2;
 { GRect<float> temp;
 m1.EncloseTransform(&r1,a->GetBounds(&temp));
 m2.EncloseTransform(&r2,b->GetBounds(&temp));
 }
 struct Point {float x,y;}; Point c2,c1;
 c1.x=(r1.x1+r1.x2)*0.5;
 c1.y=(r1.y1+r1.y2)*0.5;
 c2.x=(r2.x1+r2.x2)*0.5;
 c2.y=(r2.y1+r2.y2)*0.5;
 if(!(GAbs(r1.y1-r2.y1)<=20.0f) && !(GAbs(r1.y2-r2.y2)<=20.0f) && !(GAbs(c1.y-c2.y)<=20.0f)) {
 return c1.y<c2.y;
 }
 return c1.x<c2.x;
}
