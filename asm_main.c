#include <stdio.h>
long change_kop(long price, long paid);
int main(void) {
    long p, q;
    if (scanf("%ld %ld", &p, &q) != 2) { puts("error"); return 1; }
    printf("%ld\n", change_kop(p, q));
    return 0;
}
