#include <stdint.h>

typedef uint8_t  uint8;
typedef uint32_t uint32;

uint8 Crc8H2F(const uint8 *data, uint32 length)
{
    uint8  crc = 0xFF;        
    uint32 i;                 
    uint8  bit;               

    for (i = 0; i < length; i++)
    {
        crc = crc ^ data[i];          

        for (bit = 0; bit < 8; bit++) 
        {
            if (crc & 0x80)           /* is the top bit a 1?         */
                crc = (crc << 1) ^ 0x2F;   /* yes: shift, then XOR    */
            else
                crc = crc << 1;            /* no: just shift          */
        }
    }

    return crc ^ 0xFF;        /* flip the result and return it       */
}