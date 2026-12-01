#include <stdint.h>

#ifndef __RESTRICT
#define __RESTRICT
#endif

#include "TM4C123GH6PM.h"
#include "bsp.h"
#include <intrinsics.h> // for __enable_interrupt()

#define EnableClock (1U << 5)




int main()
{
  
  
  // SYSCTL_RCGCGPIO_R = EnableClock;
  SYSCTL->RCGC2 = EnableClock;
  // SYSCTL_GPIOHBCTL_R |= EnableClock;    // enable AHB for gpiof
  SYSCTL->GPIOHBCTL |= EnableClock;
  // GPIO_PORTF_AHB_DIR_R = LED_RED | LED_BLUE | LED_GREEN;  // config output
  GPIOF_AHB->DIR = LED_RED | LED_BLUE | LED_GREEN;
  // GPIO_PORTF_AHB_DEN_R = LED_RED | LED_BLUE | LED_GREEN; // digtal function
  GPIOF_AHB->DEN = LED_RED | LED_BLUE | LED_GREEN;
  
  
  SysTick->LOAD = SYS_CLOCK_HZ/2U - 1;
  SysTick->VAL = 0;
  SysTick->CTRL = 1U << 2 | 1U << 1 | 1U;

  SysTick_Handler();
  
  __enable_interrupt();
  while(1) {
        GPIOF_AHB->DATA_Bits[LED_GREEN] = LED_GREEN;
        GPIOF_AHB->DATA_Bits[LED_GREEN] = 0U;

  }
  // return 0;
}

