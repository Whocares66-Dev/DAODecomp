namespace std {
template<class T> class vector {
public:
    bool operator==(const void* other);
    bool operator!=(const void* other);
};
}

// FUNCTION: 0x00633160
bool std::vector<unsigned int>::operator!=(const void* other)
{
    return !operator==(other);
}
