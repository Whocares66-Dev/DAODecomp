void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class T> unsigned int* DerefValidListIterator(void* optionalIterator);
};

// FUNCTION: 0x0079A190
template<class T> unsigned int* Core::DerefValidListIterator(void* optionalIterator)
{
    int* it = (int*)optionalIterator;
    if (((char*)it)[8] != 0) {
        if (it[0] == 0) {
            _invalid_parameter_noinfo();
        }
        if (it[1] == ((int*)it[0])[1]) {
            _invalid_parameter_noinfo();
        }
        return (unsigned int*)(it[1] + 8);
    }
    return (unsigned int*)((char*)this + 0xc);
}

template unsigned int* Core::DerefValidListIterator<int>(void*);
