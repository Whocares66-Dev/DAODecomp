class Vector3 { public: float x,y,z; static Vector3* __cdecl ProjectOnto(Vector3* __restrict out, const Vector3* a, const Vector3* b); };
// FUNCTION: 0x0076EA20
Vector3* __cdecl Vector3::ProjectOnto(Vector3* __restrict out, const Vector3* a, const Vector3* b) {
float dot = a->x * b->x + a->y * b->y + a->z * b->z;
float len = b->x * b->x + b->y * b->y + b->z * b->z;
float k = dot / len;
out->x = b->x * k;
out->y = b->y * k;
out->z = b->z * k;
return out;
}

