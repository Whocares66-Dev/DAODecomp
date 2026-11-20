template<class T> struct GPoint { T x, y; GPoint() {} GPoint(T a, T b) : x(a), y(b) {} };
class GMatrix2D { float m[6]; public: void SetIdentity(); void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; };
struct Entry { char pad[0x20]; GPoint<float> point; char pad2[8]; };
struct Data { char pad[0x8f8]; Entry entries[4]; };
class AnonymousThis;
typedef struct { bool FUN_009969D0(float, float, unsigned*); } AnonymousTarget;
class AnonymousThis {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual Data* v16();
 char pad[0x98]; AnonymousTarget* unk9C;
 void FUN_0097B040(GMatrix2D*);
 bool FUN_0092BCE0(unsigned, GPoint<float>*, unsigned*);
};
// Transforms a stored point and forwards it to the associated object.
// FUNCTION: 0x0092BCE0
bool AnonymousThis::FUN_0092BCE0(unsigned index, GPoint<float>* out, unsigned* arg) {
 Data* data = v16();
 if (!data) return false;
 Entry* entry; if (index >= 4) entry = 0; else entry = &data->entries[index];
 GPoint<float> pt(entry->point.x, entry->point.y);
 GMatrix2D matrix;
 matrix.SetIdentity();
 FUN_0097B040(&matrix);
 GPoint<float> result;
 matrix.TransformByInverse(&result, pt);
 if (out) { out->x = result.x; out->y = result.y; }
 return unk9C->FUN_009969D0(result.x, result.y, arg);
}




