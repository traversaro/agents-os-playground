#include <errno.h>
#undef EINTR
int main() {
#ifdef EINTR
    return 1;
#endif
}
