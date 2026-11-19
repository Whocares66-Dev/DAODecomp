void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
class SQObject {
public:
    char pad0[0x14];
    void** first;
    void** last;
    void GetClasses(unsigned int* count, void*** data);
};
}

// FUNCTION: 0x0046C790
void Renderer::SQObject::GetClasses(unsigned int* count, void*** data)
{
    unsigned int n;
    if (first == 0)
        n = 0;
    else
        n = ((int)last - (int)first) >> 2;
    *count = n;
    if (n > 0) {
        void** p = first;
        int d = 0;
        if (p != 0)
            d = ((int)last - (int)p) >> 2;
        if (p == 0 || d == 0) {
            p = 0;
        } else {
            if (p > last)
                _invalid_parameter_noinfo();
            if (p >= last)
                _invalid_parameter_noinfo();
        }
        *data = p;
    }
}
