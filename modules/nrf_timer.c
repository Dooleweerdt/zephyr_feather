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
    static bool run_once = true;

    if (true == run_once){
        run_once = false;
        nrfx_timer_config_t timer_config = NRFX_TIMER_DEFAULT_CONFIG(1000000);
    	timer_config.bit_width = NRF_TIMER_BIT_WIDTH_32;
        bool status = nrfx_timer_init(&timer_t_inst, &timer_config, NULL);
        printk("nrf_timer_get_time - Timer initialized with status: %d\n", status);
        NRFX_ASSERT(status == NRFX_SUCCESS);

        nrfx_timer_enable(&timer_t_inst);

        // TBD: Maybe the CC channels needs to be set too?
        /* Setting the timer (in counter mode) channel NRF_TIMER_CC_CHANNEL0 in the extended compare
        * mode to stop the timer and trigger an interrupt if internal counter register is equal
        * to COUNTER_MAX_VAL.
        */
        // nrfx_timer_extended_compare(&timer_c_inst, NRF_TIMER_CC_CHANNEL0, COUNTER_MAX_VAL,
        //                             NRF_TIMER_SHORT_COMPARE0_STOP_MASK, true);
    }

    uint32_t timer_value = nrfx_timer_capture(&timer_t_inst, NRF_TIMER_CC_CHANNEL0);
    //printk("nrf_timer_get_time - Timer value: %u\n", timer_value);
    return mp_obj_new_int_from_uint(timer_value);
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