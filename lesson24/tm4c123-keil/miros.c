#include <stdint.h> // C99 standard integers
#include "miros.h"
#include "qassert.h"
#include "TM4C123GH6PM.h" /* the TM4C MCU Peripheral Access Layer (TI) */

Q_DEFINE_THIS_FILE

OSThread * volatile OS_curr; // pointer to current threat
OSThread * volatile OS_next; // pointer to next threat

OSThread *OS_thread[32 + 1]; // array of threads started so far
uint8_t OS_threadNum; // number of threads started so far
uint8_t OS_currIdx;  // current thread index for round robin



void OS_init(void) {
    /* set the PendSV interrupt priority to the lowest level*/
    *(uint32_t volatile *)0xE000ED20 |= (0xFFU << 16);
}


/** OS_sched 会触发PendSV_Handler **/
void OS_sched(void) {
    ++OS_currIdx;
    
    if(OS_currIdx == OS_threadNum) {
        OS_currIdx = 0U;
    }
    OS_next = OS_thread[OS_currIdx];
        
    if(OS_next != OS_curr) {
        *(uint32_t volatile *)0xE000ED04 = (1U << 28);
    }
    __enable_irq();
};

void OS_run(void) {
    // callback to configure and start interrupts
    __disable_irq();
    OS_onStartup();
    OS_sched(); 
    __enable_irq();
    
    // the following code should never excute 
    Q_ERROR();
}

void OSThread_start(
        OSThread *me,
        OSThreadHandler threadHandler,
        void *stkSto, uint32_t stkSize)
{
    uint32_t *sp = (uint32_t *)((((uint32_t)stkSto + stkSize) / 8) * 8);
    uint32_t *stk_limit;

    /* fabriccate Cortex-M ISR stack frame for blink1*/
    *(--sp) = (1U<<24); // xpsr 设置THUMB
    *(--sp) = (uint32_t)threadHandler;  // PC
    *(--sp) = 0x0000000EU;  // LR
    *(--sp) = 0x0000000CU;  // R12
    *(--sp) = 0x00000003U;  // R3
    *(--sp) = 0x00000002U;  // R2
    *(--sp) = 0x00000001U;  // R1
    *(--sp) = 0x00000000U;  // R0
    
    /* Initial values for software-restored registers R4-R11. */
    *(--sp) = 0x0000000BU;  // R11
    *(--sp) = 0x0000000AU;  // R10
    *(--sp) = 0x00000009U;  // R9
    *(--sp) = 0x00000008U;  // R8
    *(--sp) = 0x00000007U;  // R7
    *(--sp) = 0x00000006U;  // R6
    *(--sp) = 0x00000005U;  // R5
    *(--sp) = 0x00000004U;  // R4
    
    /*save the top of the stack in the thread's attribute    */
    me->sp = sp;
    
    /*round up the bottom of the stack to the 8-byte boundary*/
    stk_limit = (uint32_t *)(((((uint32_t)stkSto -1U) / 8) + 1U) * 8);
    
    /*pre-fill the unused part of the stack with 0xDEADBEEF*/
    for (sp = sp - 1U; sp >= stk_limit; --sp) {
        *sp = 0xDEADBEEF;
    }
    
    Q_ASSERT(OS_threadNum < Q_DIM(OS_thread));
    
    // register the thread with the os
    OS_thread[OS_threadNum] = me;
    ++OS_threadNum;
}

/* naked 避免编译器在函数入口和出口自动调整 SP。 */
__attribute__((naked))
void PendSV_Handler(void) {
    __asm volatile (
        /* 屏蔽可屏蔽中断，保护栈切换过程。 */
        "cpsid i                       \n"

        /* R2 = &OS_curr，R1 = OS_curr（当前任务控制块的地址）。
         * 第一次调度时 OS_curr 为 NULL，直接跳到标签 1 恢复新任务。 */
        "ldr r2, =OS_curr              \n"
        "ldr r1, [r2]                  \n"
        "cbz r1, 1f                    \n"

        /* 异常入口已由硬件保存基本栈帧。这里补存旧任务的 R4–R11。
         * PUSH 让 CPU 的 SP 向低地址移动 32 字节。
         * sp 是 OSThread 的首字段，[r1] 对应 OS_curr->sp。 */
        "push {r4-r11}                 \n"
        "str sp, [r1]                  \n"

        /* R1 先取 &OS_next，再取 OS_next（新任务控制块的地址）。
         * [r1] 是 OS_next->sp，把它装进 CPU 的 SP 后就切到新任务栈。 */
        "1:                            \n"
        "ldr r1, =OS_next              \n"
        "ldr r1, [r1]                  \n"
        "ldr sp, [r1]                  \n"

        /* R2 仍是 &OS_curr，所以这条 STR 完成 OS_curr = OS_next。 */
        "str r1, [r2]                  \n"

        /* 从新任务栈恢复 R4–R11。POP 后 SP 向高地址移动 32 字节，
         * 指向新任务的基本异常栈帧。首次启动时，这是提前填好的栈帧。 */
        "pop {r4-r11}                  \n"

        /* 重新允许中断。LR 持有 EXC_RETURN，BX LR 触发异常返回。
         * 硬件恢复 R0–R3、R12、LR、PC 和 xPSR，从恢复出的 PC 开始执行。 */
        "cpsie i                       \n"
        "bx lr                         \n"
    );
}
