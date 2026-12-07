#include <stdint.h> // C99 standard integers
#ifndef MIROS_H
#define MIROS_H


/* Thread Control Block(TCB)*/
typedef struct {
    void *sp;  /* stack pointer */
    /* ... other attributes associate with a thread */
} OSThread;

typedef void (*OSThreadHandler)();

void OS_init(void);


/* this function must be called with interrupt Disabled */
void OS_sched(void);

void OS_run(void);

void OS_onStartup(void);

void OSThread_start(
        OSThread *me,
        OSThreadHandler threadHandler,
        void *stkSto, uint32_t stkSize
);


#endif /* MIROS_H */