extern void svf_assert_eq(int, int);
extern int nondet(void);

__attribute__((minsize)) int main(void)
{
    char *p = nondet() ? 0 : "xy";
    int expected = nondet() ? 1 : 0;
    svf_assert_eq(&p[0] != 0 ? 1 : 0, expected);
    char *live = nondet() ? "ab" : "cd";
    svf_assert_eq(&live[0] != 0 ? 1 : 0, 1);
    return 0;
}
