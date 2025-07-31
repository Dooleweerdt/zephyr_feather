// Include MicroPython API.
#include "py/runtime.h"

// Include Zephyr API.
#include <zephyr/device.h>
#include <zephyr/sys/printk.h>
#include <nrfx_timer.h>

/** @brief Symbol specifying timer instance to be used in counter mode (C). */
#define TIMER_C_INST_IDX 2

// Get nrfx_timer driver from devicetree
static const nrfx_timer_t timer_t_inst = NRFX_TIMER_INSTANCE(TIMER_C_INST_IDX);


static mp_obj_t nrf_timer_get_time(void) {
    bool run_once = true;

    if (true == run_once){
        nrfx_timer_config_t timer_config = NRFX_TIMER_DEFAULT_CONFIG(1000000);
    	timer_config.bit_width = NRF_TIMER_BIT_WIDTH_32;
        bool status = nrfx_timer_init(&timer_t_inst, &timer_config, NULL);
        printk("nrf_timer_get_time - Timer initialized with status: %d\n", status);
        NRFX_ASSERT(status == NRFX_SUCCESS);
    }
    printk("nrf_timer_get_time - Returning 100...\n");
    return mp_obj_new_int_from_uint(100);
}
static MP_DEFINE_CONST_FUN_OBJ_0(nrf_timer_get_time_obj, nrf_timer_get_time);


// Define all attributes of the module.
// Table entries are key/value pairs of the attribute name (a string)
// and the MicroPython object reference.
// All identifiers and strings are written as MP_QSTR_xxx and will be
// optimized to word-sized integers by the build system (interned strings).
static const mp_rom_map_elem_t nrf_timer_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_nrfx_timer) },
    { MP_ROM_QSTR(MP_QSTR_get_time), MP_ROM_PTR(&nrf_timer_get_time_obj) },
};
static MP_DEFINE_CONST_DICT(nrf_timer_module_globals, nrf_timer_globals_table);

// Define module object.
const mp_obj_module_t nrf_timer_module = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t *)&nrf_timer_module_globals,
};

// Register the module to make it available in Python.
MP_REGISTER_MODULE(MP_QSTR_nrf_timer, nrf_timer_module);