namespace std {
template<class T>
class vector {
public:
    bool empty();
    bool VectorContains(unsigned int* value);
    int pad[4];
};
}

class Store {
public:
    int GetSellPrice(void* item, int arg3);
    int WillBuy(void* item, int unused, int arg3);
    char pad0[0x474];
    int money;
    int maxBuyPrice;
    std::vector<unsigned int> willNotBuy;
    std::vector<unsigned int> willOnlyBuy;
};

// FUNCTION: 0x007EBD00
int Store::WillBuy(void* item, int unused, int arg3)
{
    bool bl = true;
    if (!willNotBuy.empty()) {
        unsigned int key = *(unsigned short*)((char*)item + 0x464);
        bl = !willNotBuy.VectorContains(&key);
    } else {
        if (!willOnlyBuy.empty()) {
            unsigned int key = *(unsigned short*)((char*)item + 0x464);
            bl = willOnlyBuy.VectorContains(&key) == 1;
        }
    }
    int price = GetSellPrice(item, arg3);
    bool ok;
    if ((money == -1 || money >= price) && (maxBuyPrice == -1 || maxBuyPrice >= price)) {
        ok = true;
    } else {
        ok = false;
    }
    if (bl && ok) {
        return 1;
    }
    return 0;
}
