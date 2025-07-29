/* PPM decoding using Zephyr - Using Timer 2 and EXTI on Pin 1.08 ("D5")" */
/* - Started after mp_init */

#define PPM_DECODE_STACK_SIZE 500
#define PPM_DECODE_PRIORITY 5

void ppm_decode_setup_task(void *, void *, void *);

K_THREAD_DEFINE(my_tid, PPM_DECODE_STACK_SIZE,
                ppm_decode_setup_task, NULL, NULL, NULL,
                PPM_DECODE_PRIORITY, 0, 0);

void ppm_decode_setup_task(void *, void *, void *)
{
    // Setup Timer 2 as a counter

    // Setup Pin 1.08 as an input with EXTI

    // When this task terminates, the EXTI-ISR will continue to run, sampling the PPM signal.
}
