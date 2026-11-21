namespace Math { class Vector4f { public: float x,y,z,w; void Saturate(); }; }
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
// FUNCTION: 0x0053DD70
void Math::Vector4f::Saturate() {
 x=MAX(0.0f,MIN(1.0f,x));
 y=MAX(0.0f,MIN(1.0f,y));
 z=MAX(0.0f,MIN(1.0f,z));
 w=MAX(0.0f,MIN(1.0f,w));
}

