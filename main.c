#include <stdio.h>
#include <stdint.h>

typedef uint8_t  uint8;
typedef uint32_t uint32;

#define PAYLOAD_SIZE 6            

/* These two functions live in e2e_p22.c */
void  E2E_P22Protect(uint8 *data, uint32 length, uint8 *counter);
uint8 E2E_P22Check  (uint8 *data, uint32 length, uint8 *counter);

/* Turn a result number into words, so we can print it nicely */
void PrintResult(uint8 result)
{
    if (result == 0)      printf("OK - good message\n");
    else if (result == 1) printf("OK, but some messages were lost\n");
    else if (result == 2) printf("REPEATED - the same message came again\n");
    else if (result == 3) printf("WRONG SEQUENCE - too many were missed\n");
    else                  printf("ERROR - the data is broken (CRC failed)\n");
}

int main(void)
{
    uint8 frame[PAYLOAD_SIZE + 2];    
    uint8 received[PAYLOAD_SIZE + 2];
    int   length = PAYLOAD_SIZE + 2;  
    int   value;
    int   i;

    uint8 senderCounter   = 0;   
    uint8 receiverCounter = 0; 
    uint8 result;

    printf("Enter %d payload bytes:\n", PAYLOAD_SIZE);

    for (i = 0; i < PAYLOAD_SIZE; i++)
    {
        printf("  payload byte %d (0 to 255): ", i);

        if (scanf("%d", &value) != 1)   
        {
            printf("That was not a number. Stopping.\n");
            return 1;                   
        }

        frame[2 + i] = (uint8)value;     
    }

    /* byte 0 (CRC) and byte 1 (counter) get filled in by Protect */
    frame[0] = 0;
    frame[1] = 0;

    /* -------- 2) SENDER: protect the frame -------- */
    E2E_P22Protect(frame, length, &senderCounter);

    printf("\n[Sender] Protected frame: ");
    for (i = 0; i < length; i++)
        printf("%02X ", frame[i]);
    printf("\n");
    printf("[Sender] byte 0 = CRC, byte 1 = counter (%u), bytes 2-7 = payload\n",
           senderCounter);

    /* -------- 3) "send" the frame (copy the bytes across) -------- */
    for (i = 0; i < length; i++)
        received[i] = frame[i];

    /* -------- 4) RECEIVER: check the frame -------- */
    result = E2E_P22Check(received, length, &receiverCounter);

    printf("\n[Receiver] Check result: ");
    PrintResult(result);

    return 0;
}