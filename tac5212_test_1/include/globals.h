#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <Wire.h>
#include "AudioTools.h"

#define CFG_META_SWITCH (255)
#define CFG_META_DELAY  (254)
#define CFG_META_BURST  (253)
#define TAC5212_I2C_ADDRESS 0x50 

typedef unsigned char cfg_u8;
typedef union {
    struct {
        cfg_u8 offset;
        cfg_u8 value;
    };
    struct {
        cfg_u8 command;
        cfg_u8 param;
    };
} cfg_reg;

// #include "tac_power_options.h"
// #include "ch1_input_I2s_to_DAC.h"
// #include "ch1_input_I2s_to_DAC_24bit.h"


#endif