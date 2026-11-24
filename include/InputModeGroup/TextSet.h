// Included in InputModeGroup's public scope; a direct include loads the owner.
#ifndef DAO_INPUTMODEGROUP_TEXTSET_SCOPE
#include "../InputModeGroup.h"
#else
    class TextSet {
    public:
        void* FUN_0088F280(int* out, ECBase::ECString* key);
        bool Insert(const ECBase::ECString& text, unsigned char* flag);
        TextSet(bool);
        TextSet(const TextSet&);
        ~TextSet();

        __forceinline TextSet& operator=(const TextSet& o)
        {
            if (this != &o) {
                unsigned ret[2];
                void* h = map0.head;
                Iter first = {&map0, *(void**)h};
                Iter last = {&map0, h};
                map0.FUN_00460120(ret, first, last);
                map0._Copy(o.map0);
                text = o.text;
                flag = o.flag;
            }
            return *this;
        }

        std::map<ECBase::ECString, bool> map0;
        ECBase::ECString text;
        unsigned char flag;
    };
#endif
