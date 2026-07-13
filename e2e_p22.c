#include <stdint.h>

typedef uint8_t  uint8;
typedef uint32_t uint32;

uint8 Crc8H2F(const uint8 *data, uint32 length);
uint8 IncrementCounter(uint8 counter);

#define MAX_FRAME  64   /* biggest frame we support (bytes)                  */
#define MAX_DELTA  3    /* how many missed messages we allow before we call
                           it a "wrong sequence"                             */

static uint8 DataIDList[16] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10
};

#define E2E_OK             0   
#define E2E_OKSOMELOST     1   
#define E2E_REPEATED       2   
#define E2E_WRONGSEQUENCE  3   
#define E2E_ERROR          4   

static uint32 BuildCrcData(const uint8 *data, uint32 length,
                           uint8 counter, uint8 *crcData)
{
    uint32 n = 0;
    uint32 i;

    for (i = 1; i < length; i++)   /* start at 1 to skip byte 0 (the CRC) */
    {
        crcData[n] = data[i];
        n = n + 1;
    }

    crcData[n] = DataIDList[counter];   /* add the Data-ID byte at the end */
    n = n + 1;

    return n;   /* return how many bytes we put in */
}

void E2E_P22Protect(uint8 *data, uint32 length, uint8 *counter)
{
    uint8  crcData[MAX_FRAME];
    uint32 n;
    uint8  crc;

    /* Step 1: count up by 1 (this wraps 15 -> 0) */
    *counter = IncrementCounter(*counter);

    /* Step 2: put the counter into the low 4 bits of byte 1.
       Keep the top 4 bits as they were, in case they hold user data. */
    data[1] = (data[1] & 0xF0) | (*counter & 0x0F);

    /* Step 3: work out the CRC over the frame bytes + the Data-ID */
    n   = BuildCrcData(data, length, *counter, crcData);
    crc = Crc8H2F(crcData, n);

    /* Step 4: put the CRC into byte 0 */
    data[0] = crc;
}

uint8 E2E_P22Check(uint8 *data, uint32 length, uint8 *counter)
{
    uint8  crcData[MAX_FRAME];
    uint32 n;
    uint8  receivedCounter;
    uint8  receivedCRC;
    uint8  computedCRC;
    uint8  delta;

    receivedCounter = data[1] & 0x0F;

    receivedCRC = data[0];

    n = BuildCrcData(data, length, receivedCounter, crcData);
    computedCRC = Crc8H2F(crcData, n);

    if (computedCRC != receivedCRC)
        return E2E_ERROR;

    delta = (uint8)((receivedCounter - *counter + 16) % 16);

    /* remember this counter for next time */
    *counter = receivedCounter;

    if (delta > MAX_DELTA)
        return E2E_WRONGSEQUENCE;  
    else if (delta == 0)
        return E2E_REPEATED;        
    else if (delta == 1)
        return E2E_OK;              
    else
        return E2E_OKSOMELOST;     
}