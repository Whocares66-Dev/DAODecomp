struct Owner;
struct FeslBuf {
  void Reset();
};
struct FeslObject {
  int pad[6];
  int unk18;
  void FUN_00424690(const char *, const char *);
  void FUN_00424580(const char *, int);
  void FUN_0042CE70(FeslObject *, Owner *, unsigned);
  void FUN_00428530(FeslObject *, const char **, unsigned);
  void FUN_0042D2A0(FeslObject *, Owner *, unsigned, const char **, unsigned,
                    unsigned);
};
extern const char *DAT_00BF1AD8;
int FUN_0041E160(unsigned);
// Resets a message and populates its transaction, owners, period, and values.
// FUNCTION: 0x0042D2A0
void FeslObject::FUN_0042D2A0(FeslObject *msg, Owner *owners, unsigned count,
                              const char **values, unsigned n,
                              unsigned period) {
  const char *txn = DAT_00BF1AD8;
  ((FeslBuf *)msg)->Reset();
  msg->unk18 = 0x72616e6b;
  msg->FUN_00424690("TXN", txn);
  FUN_0042CE70(msg, owners, count);
  msg->FUN_00424580("periodId", FUN_0041E160(period));
  FUN_00428530(msg, values, n);
}
