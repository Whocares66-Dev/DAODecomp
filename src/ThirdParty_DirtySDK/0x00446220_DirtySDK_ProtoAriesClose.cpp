namespace DirtySDK {
struct ProtoAriesRef { int ssl; int pad[23]; int state; int pad64[2]; int outputSize; int outputCapacity; };
void ProtoSSLDestroy(int ssl);
// FUNCTION: 0x00446220
int ProtoAriesClose(ProtoAriesRef* param) {
    if (param->ssl != 0) {
        ProtoSSLDestroy(param->ssl);
        param->ssl = 0;
    }
    param->outputSize = 0;
    param->outputCapacity = 0;
    param->state = 4;
    return 0;
}
}


