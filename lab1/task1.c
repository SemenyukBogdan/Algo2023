#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint8_t data[5];
} MyDateTime;

/* Запакувати дату і час у компактну структуру */
void setMyDateTime(MyDateTime *dt, int day, int month, int year,
                   int hour, int minute, int second)
{
    uint64_t packed = 0;
    packed |= ((uint64_t)day    & 0x1F);        /* біти  0-4  : день    (5 біт) */
    packed |= ((uint64_t)month  & 0x0F) << 5;   /* біти  5-8  : місяць  (4 біт) */
    packed |= ((uint64_t)year   & 0xFFF) << 9;  /* біти  9-20 : рік     (12 біт)*/
    packed |= ((uint64_t)hour   & 0x1F) << 21;  /* біти 21-25 : години  (5 біт) */
    packed |= ((uint64_t)minute & 0x3F) << 26;  /* біти 26-31 : хвилини (6 біт) */
    packed |= ((uint64_t)second & 0x3F) << 32;  /* біти 32-37 : секунди (6 біт) */
    memcpy(dt->data, &packed, 5);
}

/* Функції для отримання значень з компактної структури */
int getDay(const MyDateTime *dt)    { uint64_t p=0; memcpy(&p,dt->data,5); return (int)(p       & 0x1F);  }
int getMonth(const MyDateTime *dt)  { uint64_t p=0; memcpy(&p,dt->data,5); return (int)((p>>5)  & 0x0F);  }
int getYear(const MyDateTime *dt)   { uint64_t p=0; memcpy(&p,dt->data,5); return (int)((p>>9)  & 0xFFF); }
int getHour(const MyDateTime *dt)   { uint64_t p=0; memcpy(&p,dt->data,5); return (int)((p>>21) & 0x1F);  }
int getMinute(const MyDateTime *dt) { uint64_t p=0; memcpy(&p,dt->data,5); return (int)((p>>26) & 0x3F);  }
int getSecond(const MyDateTime *dt) { uint64_t p=0; memcpy(&p,dt->data,5); return (int)((p>>32) & 0x3F);  }

int main(void)
{
    int day, month, year, hour, minute, second;
    printf("Enter D M Y H M S: ");
    scanf("%d %d %d %d %d %d", &day, &month, &year, &hour, &minute, &second);

    /* Заповнення компактної структури */
    MyDateTime myDt;
    setMyDateTime(&myDt, day, month, year, hour, minute, second);

    /* Заповнення стандартної struct tm */
    struct tm stdTm;
    memset(&stdTm, 0, sizeof(stdTm));
    stdTm.tm_mday = day;
    stdTm.tm_mon  = month - 1;     /* tm_mon: 0..11 */
    stdTm.tm_year = year - 1900;   /* tm_year: роки з 1900 */
    stdTm.tm_hour = hour;
    stdTm.tm_min  = minute;
    stdTm.tm_sec  = second;

    /* Виведення результатів */
    printf("Date and Time now: %02d.%02d.%04d %02d:%02d:%02d\n",
           getDay(&myDt), getMonth(&myDt), getYear(&myDt),
           getHour(&myDt), getMinute(&myDt), getSecond(&myDt));
    printf("My struct size: %d bytes\n",            (int)sizeof(MyDateTime));
    printf("Standard struct tm size: %d bytes\n",   (int)sizeof(struct tm));

    system("pause");
    return 0;
}
