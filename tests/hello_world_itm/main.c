#include <stdint.h>
#include <stdlib.h>

#if defined(__ARM_PCS_VFP) && defined(__VFP_FP__)
#define HAVE_ARM_VFP 1
#else
#define HAVE_ARM_VFP 0
#endif

#define ITM_PORT0_U8 (*(volatile uint8_t *)0xE0000000u)

static void itm_write_char(char ch)
{
    ITM_PORT0_U8 = (uint8_t)ch;
}

static void emit_hello_world(void)
{
    static const char message[] = "Hello, world!\n";

    for (const char *cursor = message; *cursor != '\0'; ++cursor) {
        itm_write_char(*cursor);
    }
}

int main(void)
{
    emit_hello_world();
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

extern void initialise_monitor_handles(void);

void _start(void)
{
    initialise_monitor_handles();
    main();
    exit(0);
}

__attribute__((used)) void _fini(void) {}