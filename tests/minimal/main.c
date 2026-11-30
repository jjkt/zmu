#include <stdint.h>
#include <stdlib.h>

#if defined(__ARM_PCS_VFP) && defined(__VFP_FP__)
#define HAVE_ARM_VFP 1
#else
#define HAVE_ARM_VFP 0
#endif

int main(void)
{
    return 0;
}

void SystemInit(void)
{
#if HAVE_ARM_VFP
#define SCB_CPACR (*(volatile uint32_t *)0xE000ED88u)
    // enable FPU
    SCB_CPACR |= (0xFu << 20);
    asm volatile("dsb 0xF" ::: "memory");
    asm volatile("isb 0xF" ::: "memory");
#endif
}

void _start(void)
{
    main();
    exit(0);
}

__attribute__((used)) void _fini(void) {}