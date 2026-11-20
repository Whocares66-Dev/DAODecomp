struct TiXmlString {
 struct Rep { unsigned size; unsigned capacity; char str[1]; };
 Rep* rep_; static Rep nullrep_;
 void init(unsigned sz, unsigned cap);
};
// FUNCTION: 0x004B50F0
void TiXmlString::init(unsigned sz, unsigned cap) {
 if (cap) {
   rep_ = (Rep*)new int[(cap + 15) >> 2];
   rep_->size = sz;
   rep_->str[sz] = 0;
   rep_->capacity = cap;
 } else rep_ = &nullrep_;
}
