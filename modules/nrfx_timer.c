// Include MicroPython API.
#include "py/runtime.h"

// Include Zephyr API.
#include <zephyr/device.h>
//#include <zephyr/drivers/timer.h>
#include <zephyr/sys/printk.h>

// Assuming you've configured the nrfx_timer driver correctly in your devicetree
// static const struct device *timer_dev = DEVICE_DT_GET(DT_ALIAS(timer0));

// static void timer_callback(const struct device *dev, void *user_data) {
//     // This function is called when the timer interrupt occurs
//     printk("Timer interrupt!\n");
//     // Handle the timer event (e.g., toggle an LED, update a counter)
// }

// int main(void) {
//     if (!device_is_ready(timer_dev)) {
//         printk("Timer device not ready\n");
//         return 1;
//     }

//     // Configure the timer (example - adjust according to your needs)
//     struct timer_config config = {
//         .frequency = 16000000, // Example: 16 MHz clock
//         .mode = TIMER_MODE_TIMER, // Or TIMER_MODE_COUNTER
//         .oneshot = false, // Repeat mode
//         .callback = timer_callback, // Callback function
//         .user_data = NULL
//     };
//     timer_config(timer_dev, &config);

//     // Start the timer
//     timer_start(timer_dev);

//     // Do other tasks...

//     return 0;
// }

static mp_obj_t nrfx_timer_get_time(mp_obj_t self_in) {
    bool run_once = true;

    if (true == run_once){
        printk("nrfx_timer_get_time - Initializing timer...\n");
        run_once = false;
    }
    printk("nrfx_timer_get_time - Returning 100...\n");
    return mp_obj_new_int_from_uint(100);
}
static MP_DEFINE_CONST_FUN_OBJ_1(nrfx_timer_get_time_obj, nrfx_timer_get_time);


// Define all attributes of the module.
// Table entries are key/value pairs of the attribute name (a string)
// and the MicroPython object reference.
// All identifiers and strings are written as MP_QSTR_xxx and will be
// optimized to word-sized integers by the build system (interned strings).
static const mp_rom_map_elem_t nrfx_timer_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_nrfx_timer) },
    { MP_ROM_QSTR(MP_QSTR_get_time),    MP_ROM_PTR(&nrfx_timer_get_time_obj) },
};
static MP_DEFINE_CONST_DICT(nrfx_timer_module_globals, nrfx_timer_globals_table);

// Define module object.
const mp_obj_module_t nrfx_timer_module = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t *)&nrfx_timer_module_globals,
};

// Register the module to make it available in Python.
MP_REGISTER_MODULE(MP_QSTR_nrfx_timer, nrfx_timer_module);