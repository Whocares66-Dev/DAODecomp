// Candidate for 0x00890C60 InputModes::Group.

void __cdecl _invalid_parameter_noinfo();

class InputModes {
public:
    void Group(void* name);
    int* FindName(int* out, void* name);
    void* GroupAt(void* name);
};

// FUNCTION: 0x00890C60
void InputModes::Group(void* name)
{
    if (this == 0) {
        _invalid_parameter_noinfo();
    }
    int local[2];
    int* p = FindName((int*)local, name);
    if (*p == 0 || *p != (int)this) {
        _invalid_parameter_noinfo();
    }
    GroupAt(name);
}
