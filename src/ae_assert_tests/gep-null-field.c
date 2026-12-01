extern void svf_assert_eq(int, int);
extern int nondet(void);

struct S { int x, y; } object;

__attribute__((minsize)) int main(void)
{
    struct S *p = nondet() ? 0 : &object;
    int expected = nondet() ? 1 : 0;
    svf_assert_eq(&p->x != 0 ? 1 : 0, expected);
    return 0;
}
