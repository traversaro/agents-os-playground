#include <qcbor/qcbor_encode.h>
#include <qcbor/qcbor_spiffy_decode.h>
#include "check.h"
int main(void) { UsefulBuf_MAKE_STACK_UB(b, 100); QCBOREncodeContext e; QCBOREncode_Init(&e, b); QCBOREncode_OpenMap(&e); QCBOREncode_AddInt64ToMap(&e, "i", -70000); QCBOREncode_AddDoubleToMap(&e, "d", 1.5); QCBOREncode_AddBoolToMap(&e, "b", true); QCBOREncode_CloseMap(&e); UsefulBufC o; CHECK(!QCBOREncode_Finish(&e, &o)); for (size_t i = 0; i < o.len; i++) printf("%02x", ((unsigned char*)o.ptr)[i]); puts(""); QCBORDecodeContext d; QCBORDecode_Init(&d, o, QCBOR_DECODE_MODE_NORMAL); QCBORDecode_EnterMap(&d, 0); int64_t i; double x; QCBORDecode_GetInt64InMapSZ(&d, "i", &i); QCBORDecode_GetDoubleInMapSZ(&d, "d", &x); QCBORDecode_ExitMap(&d); CHECK(!QCBORDecode_Finish(&d) && i == -70000 && x == 1.5); }
