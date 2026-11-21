struct Part { char pad[0x18]; float x,y; unsigned FUN_009AF500(); };
struct FUN_009966E0_owner { char pad[0x2c]; Part part; char pad4c[8]; unsigned width; int* FUN_009966E0(); };
struct Point { float x,y; __forceinline Point(float a,float b):x(a),y(b) {} __forceinline Point() {} };
__forceinline Point adjust(Point p, Part* part, float* q) { Point r; r.x = (part->x - q[0]) + p.x; r.y = (part->y - q[1]) + p.y; return r; }
struct FUN_009992E0_owner {
 char pad[0x10]; FUN_009966E0_owner* obj;
 char FUN_00998FE0(unsigned, float*, int*, int*, char);
 char FUN_009992E0(unsigned, float*, int*, int*, char);
};
// Adjusts a rectangle using the associated object's offsets.
// FUNCTION: 0x009992E0
char FUN_009992E0_owner::FUN_009992E0(unsigned a, float* p, int* c, int* d, char e) {
 char result = FUN_00998FE0(a,p,c,d,e);
 if (result) {
  Point offset; offset.x = -(float)obj->width;
  offset.y = -(float)obj->part.FUN_009AF500();
  p[0] += offset.x; p[2] += offset.x; p[1] += offset.y; p[3] += offset.y;
  float* q = (float*)obj->FUN_009966E0();
  Point v1 = adjust(Point(p[0],p[1]), &obj->part, q);
  p[0]=v1.x; p[1]=v1.y;
  Point v2 = adjust(Point(p[2],p[3]), &obj->part, q);
  p[2]=v2.x; p[3]=v2.y;
  float x1=v1.x, y1=v1.y, x2=v2.x, y2=v2.y;
  Point delta(q[0], q[1]);
  p[0] = delta.x + x1; p[2] = delta.x + x2; p[1] = delta.y + y1; p[3] = delta.y + y2;
 }
 return result;
}



