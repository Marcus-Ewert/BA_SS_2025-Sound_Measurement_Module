cfg_reg DAC_ch1_mixer_signal_generator_activate[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x11 }, // Switch to page 17
    { 254, 10 }, // delay 10ms
    // { 0xfd, 0x05 }, // CFG_META_BURST, write 5 bytes 
    // { 0x68, 0x00, 0x00, 0x40, 0x00}, 
    // { 0x68, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[15:8]
    // { 0x69, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[7:0]
    { 0x6a, 0x40}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[15:8]
    { 0x6b, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_ch1_mixer_signal_generator_deactivate[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x11 }, // Switch to page 17
    { 254, 10 }, // delay 10ms
    // { 0xfd, 0x05 }, // CFG_META_BURST, write 5 bytes 
    // { 0x68, 0x00, 0x00, 0x40, 0x00}, 
    // { 0x68, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[15:8]
    // { 0x69, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[7:0]
    { 0x6a, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[15:8]
    { 0x6b, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_ch1_ch2_signal_generator_activate[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x11 }, // Switch to page 17
    { 254, 10 }, // delay 10ms
    // w a0 68 40 00 40 00 
    { 0x68, 0x40}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[15:8]
    { 0x69, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[7:0]
    { 0x6a, 0x40}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[15:8]
    { 0x6b, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_ch1_ch2_signal_generator_deactivate[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x11 }, // Switch to page 17
    { 254, 10 }, // delay 10ms
    { 0x68, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[15:8]
    { 0x69, 0x00}, // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[7:0]
    { 0x6a, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[15:8]
    { 0x6b, 0x00}, // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_1000Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xb1}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0x9a}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0x9c}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7e}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0xe7}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0xaa}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0x4b}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x6d}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0xde}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x28}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x00}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x10}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0xb5}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0x15}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0x0f}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_100Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xdd}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0xb8}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0x5c}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0xfd}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0x31}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0x53}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x72}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0xd0}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x06}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0xa0}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x01}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0xac}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0xeb}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0x7c}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_800Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xe2}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0xc0}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0x50}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0x4c}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0x7e}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0x53}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x93}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0x6c}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x00}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x80}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x0d}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0x61}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0x30}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0x4d}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};
cfg_reg DAC_beep_generator_630Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xb4}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0xbb}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0xec}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0x90}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0xa3}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0xa5}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x55}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0xb3}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0xfc}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x00}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x0a}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0x8b}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0x35}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0xe0}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_500Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xaa}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0x6f}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0x24}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0xb9}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0xd7}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0x58}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x8c}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0xdb}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x22}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x80}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x08}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0x5f}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0x21}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0x36}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_400Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0x4b}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0x97}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0x34}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0xd3}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0x17}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0xb4}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x3c}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0x0a}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x2c}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x00}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x06}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0xb2}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0xf1}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0xd2}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

cfg_reg DAC_beep_generator_315Hz[] = {
    { 0x00, 0x00 }, // Switch to page 0
    { 0x7f, 0x00 }, // ??
    { 254, 10 }, // delay 10ms
    { 0x00, 0x12 }, // Switch to page 18
    { 254, 10 }, // delay 10ms
    { 0x20, 0xb0}, // Programmable DAC BEEP GEN sin(x) coefficient byte[31:24]
    { 0x21, 0xf2}, // Programmable DAC BEEP GEN sin(x) coefficient byte[23:16]
    { 0x22, 0xac}, // Programmable DAC BEEP GEN sin(x) coefficient byte[15:8]
    { 0x23, 0x00}, // Programmable DAC BEEP GEN sin(x) coefficient byte[7:0]
    { 0x24, 0x7f}, // Programmable DAC BEEP GEN cos(x) coefficient byte[31:24]
    { 0x25, 0xe4}, // Programmable DAC BEEP GEN cos(x) coefficient byte[23:16]
    { 0x26, 0x25}, // Programmable DAC BEEP GEN cos(x) coefficient byte[15:8]
    { 0x27, 0xe1}, // Programmable DAC BEEP GEN cos(x) coefficient byte[7:0]
    { 0x28, 0x99}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[31:24]
    { 0x29, 0x42}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[23:16]
    { 0x2a, 0x0a}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[15:8]
    { 0x2b, 0x00}, // Programmable DAC BEEP GEN2 sin(x) coefficient byte[7:0]
    { 0x2c, 0x05}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[31:24]
    { 0x2d, 0x46}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[23:16]
    { 0x2e, 0xc0}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[15:8]
    { 0x2f, 0xda}, // Programmable DAC BEEP GEN2 cos(x) coefficient byte[7:0]
    { 254, 10 }, // delay 10ms
    { 0x00, 0x00 }, // Switch to page 0
    { 254, 10 }, // delay 10ms
};

 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 