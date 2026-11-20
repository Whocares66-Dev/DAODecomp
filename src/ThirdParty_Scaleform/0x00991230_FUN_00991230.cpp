struct Data { char pad[16]; float x, y, z; };
struct Input { char pad[12]; Data* data; };
class FUN_00991230_Class { public: char pad[64]; float x,y,z; void FUN_00991230(Input* input, float scale); };
__forceinline float maximum(float a, float b) { return b < a ? a : b; }
// Updates the three maximum scaled dimensions from the input.
// FUNCTION: 0x00991230
void FUN_00991230_Class::FUN_00991230(Input* input, float scale) {
 float a = input->data->x;
 float b = input->data->y;
 if (a == 0.0f) a = 960.0f;
 if (b == 0.0f) b = 64.0f;
 x = maximum(x, scale * a);
 y = maximum(y, scale * b);
 z = maximum(z, scale * input->data->z);
}




