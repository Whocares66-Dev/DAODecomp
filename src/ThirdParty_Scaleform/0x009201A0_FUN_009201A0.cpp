// Finds the lower bound of the key in a sorted sequence of 16-byte records.
// FUNCTION: 0x009201A0
int FUN_009201A0(int** sequence, int* key) {
    int count = ((int*)sequence)[1];
    int index = 0;
    if (count > 0) {
        int* entries = *sequence;
        int value = *key;
        do {
            int half = count >> 1;
            int middle = index + half;
            if (entries[middle * 4 + 1] - value < 0) {
                index = middle + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return index;
}
