#include <stdint.h>

typedef uint8_t uint8;

uint8 IncrementCounter(uint8 counter)
{
    counter = counter + 1;

    if (counter > 15)       
        counter = 0;         

    return counter;
}