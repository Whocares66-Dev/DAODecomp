class GFxMovieDataDefFileKeyInterface {
public:
    unsigned char vfunction6(void* param_1, int* param_2);
    unsigned int FUN_00917A20(int param_2);
};

// FUNCTION: 0x00917AC0
unsigned char GFxMovieDataDefFileKeyInterface::vfunction6(void* param_1, int* param_2)
{
    if (this != (GFxMovieDataDefFileKeyInterface*)*param_2)
        return false;
    return ((GFxMovieDataDefFileKeyInterface*)param_1)->FUN_00917A20(param_2[1]);
}
