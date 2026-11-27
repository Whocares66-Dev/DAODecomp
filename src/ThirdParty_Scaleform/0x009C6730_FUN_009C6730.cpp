typedef void(__thiscall *Callback)(void *, int *, int *, int *);
static struct {
  int pad0[4];
  void *iface;
  // Calls the embedded interface twice with successive fields and input blocks.
  // FUNCTION: 0x009C6730
  void FUN_009C6730(int **object, int *values) {
    (*(Callback **)&iface)[13](&iface, (int *)object,
                               (int *)((char *)*object + 0x1d8), values);
    (*(Callback **)&iface)[13](&iface, (int *)object,
                               (int *)((char *)*object + 0x1dc), values + 4);
  }
} instance;
void use_instance(int **object, int *values) {
  instance.FUN_009C6730(object, values);
}
