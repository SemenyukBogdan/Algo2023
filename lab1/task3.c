
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    signed char a, b;

    /* а) 5 + 127 = -124 (переповнення) */
    a = 5;  b = 127;
    signed char res_a = (signed char)(a + b);

    /* б) 2 - 3 = -1 */
    a = 2;  b = 3;
    signed char res_b = (signed char)(a - b);

    /* в) -120 - 34 = 102 (переповнення) */
    a = -120;  b = 34;
    signed char res_c = (signed char)(a - b);

    /* г) (unsigned char)(-5) = 251 */
    a = -5;
    unsigned char res_d = (unsigned char)a;

    /* д) 56 & 38 = 32 */
    a = 56;  b = 38;
    signed char res_e = (signed char)(a & b);

    /* е) 56 | 38 = 62 */
    signed char res_f = (signed char)(a | b);

    printf("%d %d %d %d %d %d\n", res_a, res_b, res_c, res_d, res_e, res_f);

    system("pause");
    return 0;
}
