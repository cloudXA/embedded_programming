#include <stdint.h> // C99 standard integers
#include "bsp.h"
#include "miros.h"

#if 0
/* background code: non-blocking version */
int main(void) {
    BSP_init();
    while (1) {
        /* Blinky polling state machine */
        static enum {
            INITIAL,
            OFF_STATE,
            ON_STATE
        } state = INITIAL;
        static uint32_t start;
        switch (state) {
            case INITIAL:
                start = BSP_tickCtr();
                state = OFF_STATE; /* initial transition */
                break;
            case OFF_STATE:
                if ((BSP_tickCtr() - start) > BSP_TICKS_PER_SEC * 3U / 4U) {
                    BSP_ledGreenOn();
                    start = BSP_tickCtr();
                    state = ON_STATE; /* state transition */
                }
                break;
            case ON_STATE:
                if ((BSP_tickCtr() - start) > BSP_TICKS_PER_SEC / 4U) {
                    BSP_ledGreenOff();
                    start = BSP_tickCtr();
                    state = OFF_STATE; /* state transition */
                }
                break;
            default:
                //error();
                break;
        }
    }
    //return 0;
}

#endif
/* background code: sequential with blocking version */
uint32_t stack_blinky1[40];
OSThread blinky1;
// uint32_t *sp_blinky1 = &stack_blinky1[40];

void main_blink1(void) {
    
      while(1) {
            BSP_ledGreenOn();
            // BSP_delay(BSP_TICKS_PER_SEC / 4U);
            BSP_ledGreenOff();
            // BSP_delay(BSP_TICKS_PER_SEC * 3U / 4U);
      }
}

uint32_t stack_blinky2[40];
OSThread blinky2;
// uint32_t *sp_blinky2 = &stack_blinky2[40];
void main_blink2(void) {    
    
      while(1) {
            BSP_ledBlueOn();
            // BSP_delay(BSP_TICKS_PER_SEC / 4U);
            BSP_ledBlueOff();
            // BSP_delay(BSP_TICKS_PER_SEC * 3U / 4U);
      }
}

uint32_t stack_blinky3[40];
OSThread blinky3;
// uint32_t *sp_blinky3 = &stack_blinky3[40];
void main_blink3(void) {    
    
      while(1) {
            BSP_ledRedOn();
            // BSP_delay(BSP_TICKS_PER_SEC / 3U);
            BSP_ledRedOff();
            // BSP_delay(BSP_TICKS_PER_SEC * 3U / 5U);
      }
}



int main(void) {
    
    BSP_init();
    OS_init();
    
    // start blinky1 thread
    OSThread_start(&blinky1, 
             &main_blink1,
             &stack_blinky1, sizeof(stack_blinky1)
    );

    // start blinky2 thread
    OSThread_start(&blinky2, 
             &main_blink2,
             &stack_blinky2, sizeof(stack_blinky2)
    );
             
    // start blinky3 thread
    OSThread_start(&blinky3, 
             &main_blink3,
             &stack_blinky3, sizeof(stack_blinky3)
    );
    
             
    // transfer control to the RTOS to run the thread
    OS_run();         
   

    //return 0;
}



