
#include <stdio.h>
#include <stdlib.h>


typedef union {
    signed short value;
    struct {
        unsigned short magnitude : 15;  /* молодші 15 біт */
        unsigned short sign      : 1;   /* старший біт — знак */
    } bits;
} SignedShortUnion;

int main(void)
{
    signed short num;
    printf("Enter a signed short number: ");
    scanf("%hd", &num);


    SignedShortUnion u;
    u.value = num;
    char sign_union = u.bits.sign ? '-' : '+';


    char sign_bitwise = (num & (1 << 15)) ? '-' : '+';

  
    printf("%c\n", sign_union);
    printf("%c\n", sign_bitwise);  

    system("pause");
    return 0;
}
