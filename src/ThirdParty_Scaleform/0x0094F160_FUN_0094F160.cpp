struct RefCounted { int pad[3]; int refs; };
struct CopyRecord {
    int first;
    RefCounted* second;
    int third;
    CopyRecord& operator=(const CopyRecord& other);
};
// Copies the record and increments the referenced object's count.
// FUNCTION: 0x0094F160
CopyRecord& CopyRecord::operator=(const CopyRecord& other) {
    first = other.first;
    second = other.second;
    ++second->refs;
    third = other.third;
    return *this;
}
