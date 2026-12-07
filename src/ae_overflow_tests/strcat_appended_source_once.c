/* d holds "" and s holds "A", so strcat writes d[0] = 'A' and d[1] = 0,
 * inside char[2]. This fork deliberately models strcat as an unknown
 * write through its destination, so AE no longer knows d's contents and
 * gives up the length of d; only the in-bounds access below is checked. */
#include <string.h>
extern void SAFE_BUFACCESS(void *buffer, int size);
int main(void)
{
    char s[2], d[2] = "";
    s[0] = 'A';
    s[1] = 0;
    strcat(d, s);
    SAFE_BUFACCESS(d, 1);
    return 0;
}
