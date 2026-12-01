#include <stdlib.h>

extern int nondet(void);
extern void svf_assert_eq(int, int);

__attribute__((minsize)) int main(void)
{
    char *p = malloc(2);
    if (nondet())
        free(p);

    // A zero-byte GEP preserves the original address, including its freed marker.
    svf_assert_eq(&p[0] == p, 1);
    // Reusing the freed marker for another offset must not prove equality.
    int expected = nondet() ? 1 : 0;
    svf_assert_eq(&p[1] == p ? 1 : 0, expected);
    return 0;
}
