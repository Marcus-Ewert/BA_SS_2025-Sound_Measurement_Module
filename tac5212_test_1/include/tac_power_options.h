#ifndef TAC_POWER_OPTIONS_H
#define TAC_POWER_OPTIONS_H

cfg_reg activation_registers[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x76, 0xcc }, // B0P0: CH_EN Channel enable configuration register --- 11001100; first 4 Bits are input channels 1-4, last 4 bits output channels 1-4 
    { 0x78, 0xe0 }, // B0P0: PWR_CFG Power up configuration register --- 11100000; Power up all enabled ADC and PDM channels, Power up all enabled DAC channels, Power up MICBIAS, ultrasound activity detection (UAD) algorithm is disabled, voice activity detection (VAD) algorithm is disabled, ultrasound activity detection (UAG) algorithm is disabled
    { 0xfe, 0x10 }, // Delay 10ms
    { 0x02, 0x09 }, // Exit Sleep Mode with DREG and VREF Enabled 
};

cfg_reg deactivation_registers[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x78, 0x00 },
    { 0xfe, 0x10 }, // Delay 10ms
    { 0x02, 0x00 },
    { 0xfe, 0x10 }, // Delay 10ms
    { 0x02, 0x01 },
};

#endif