/*
 * Завдання 4: Аналіз IEEE 754 представлення числа float
 *
 * Використовується об'єднання (union) для доступу до бітів float:
 *   Біт 31      — знак (0 = '+', 1 = '-')
 *   Біти 30-23  — зміщена експонента (8 біт, зміщення = 127)
 *   Біти 22-0   — мантиса (23 біт)
 */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef union {
    float    f;
    uint32_t u;
    uint8_t  bytes[4];
} FloatUnion;

int main(void)
{
    FloatUnion fu;
    printf("Enter a float number: ");
    scanf("%f", &fu.f);

    /* 1) Побітове представлення (32 біти від старшого до молодшого) */
    for (int i = 31; i >= 0; i--) {
        printf("%d", (fu.u >> i) & 1);
    }
    printf("\n");

    /* 2) Побайтове представлення у шістнадцятковій системі (порядок у пам'яті) */
    printf("%02X %02X %02X %02X\n",
           fu.bytes[0], fu.bytes[1], fu.bytes[2], fu.bytes[3]);

    /* 3) Компоненти: знак, експонента, мантиса */
    int sign_bit = (fu.u >> 31) & 1;
    int exponent = (fu.u >> 23) & 0xFF;

    printf("Sign: %c Exponent: %d Mantissa: ", sign_bit ? '-' : '+', exponent);
    for (int i = 22; i >= 0; i--) {
        printf("%d", (fu.u >> i) & 1);
    }
    printf("\n");

    /* 4) Розмір union */
    printf("Union size: %d bytes\n", (int)sizeof(FloatUnion));

    system("pause");
    return 0;
}
