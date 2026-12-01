#include <stdint.h> // C99 standard integers
#include "bsp.h"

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
uint32_t *sp_blinky1 = &stack_blinky1[40];

void main_blink1(void) {
    
      while(1) {
            BSP_ledGreenOn();
            BSP_delay(BSP_TICKS_PER_SEC / 4U);
            BSP_ledGreenOff();
            BSP_delay(BSP_TICKS_PER_SEC * 3U / 4U);
      }
}

uint32_t stack_blinky2[40];
uint32_t *sp_blinky2 = &stack_blinky2[40];
void main_blink2(void) {
    
      while(1) {
            BSP_ledBlueOn();
            BSP_delay(BSP_TICKS_PER_SEC / 4U);
            BSP_ledBlueOff();
            BSP_delay(BSP_TICKS_PER_SEC * 3U / 4U);
      }
}





int main(void) {
    
    BSP_init();
    /* fabriccate Cortex-M ISR stack frame for blink1*/
    *(--sp_blinky1) = (1U<<24); // xpsr 设置THUMB
    *(--sp_blinky1) = (uint32_t)&main_blink1;  // PC
    *(--sp_blinky1) = 0x0000000EU;  // LR
    *(--sp_blinky1) = 0x0000000CU;  // R12
    *(--sp_blinky1) = 0x00000003U;  // R3
    *(--sp_blinky1) = 0x00000002U;  // R2
    *(--sp_blinky1) = 0x00000001U;  // R1
    *(--sp_blinky1) = 0x00000000U;  // R0
    /* Initial values for software-restored registers R4-R11. */
    *(--sp_blinky1) = 0x0000000BU;  // R11
    *(--sp_blinky1) = 0x0000000AU;  // R10
    *(--sp_blinky1) = 0x00000009U;  // R9
    *(--sp_blinky1) = 0x00000008U;  // R8
    *(--sp_blinky1) = 0x00000007U;  // R7
    *(--sp_blinky1) = 0x00000006U;  // R6
    *(--sp_blinky1) = 0x00000005U;  // R5
    *(--sp_blinky1) = 0x00000004U;  // R4
    
    
    /* fabriccate Cortex-M ISR stack frame for blink2*/
    *(--sp_blinky2) = (1U<<24); // xpsr 设置THUMB
    *(--sp_blinky2) = (uint32_t)&main_blink2;  // PC
    *(--sp_blinky2) = 0x0000000EU;  // LR
    *(--sp_blinky2) = 0x0000000CU;  // R12
    *(--sp_blinky2) = 0x00000003U;  // R3
    *(--sp_blinky2) = 0x00000002U;  // R2
    *(--sp_blinky2) = 0x00000001U;  // R1
    *(--sp_blinky2) = 0x00000000U;  // R0
    /* Initial values for software-restored registers R4-R11. */
    *(--sp_blinky2) = 0x0000000BU;  // R11
    *(--sp_blinky2) = 0x0000000AU;  // R10
    *(--sp_blinky2) = 0x00000009U;  // R9
    *(--sp_blinky2) = 0x00000008U;  // R8
    *(--sp_blinky2) = 0x00000007U;  // R7
    *(--sp_blinky2) = 0x00000006U;  // R6
    *(--sp_blinky2) = 0x00000005U;  // R5
    *(--sp_blinky2) = 0x00000004U;  // R4
    
    
    while(1) {
    }

    //return 0;
}



