
#ifndef UTILS_H
#define UTILS_H

// takes an Address and Value to write to the TAC
// can do burst writes and delays as special Addresses
int i2c_write(unsigned char *data, int n);

// Transmits a config for the TAC5212
void transmit_registers(cfg_reg *r, int n);

// Reads the passed Register from the TAC5212 and writes the Result to Serial
uint8_t read_register(uint8_t reg);

#endif