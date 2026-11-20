struct Pair24 { unsigned a,b,c,d,e,f; };
// FUNCTION: 0x009E3BF0
void FUN_009E3BF0(Pair24* first, Pair24* second) {
    Pair24 temp = *first;
    *first = *second;
    *second = temp;
}
