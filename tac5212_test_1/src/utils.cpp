#include "globals.h"
#include "utils.h"

#ifndef TAC5212_I2C_ADDRESS
#define TAC5212_I2C_ADDRESS 0x50
#endif

int i2c_write(unsigned char *data, int n)
{
  Wire.beginTransmission(TAC5212_I2C_ADDRESS);
  // Serial.print("Trying to write to 0x");
  // Serial.println(TAC5212_I2C_ADDRESS, HEX);

  for (int i = 0; i < n; i++)
  {
    Wire.write(data[i]);
    // Serial.print("Writing 0x");
    // Serial.println(data[i], HEX);
  }
  int result = Wire.endTransmission(); // 0 = Erfolg
  switch (result)
  {
  case 0:
    Serial.println("Transmission Successful.");
    break;
  case 1:
    Serial.println("WARNING: data too long to fit in transmit buffer.");
    break;
  case 2:
    Serial.println("WARNING: received NACK on transmit of address.");
    break;
  case 3:
    Serial.println("WARNING: received NACK on transmit of data.");
    break;
  case 4:
    Serial.println("WARNING: other error.");
    break;
  case 5:
    Serial.println("WARNING: timeout");
    break;

  default:
    Serial.println("WARNING: Undefined Return Value on TwoWire.endTransmission()");
    break;
  }
  return result;
}

void transmit_registers(cfg_reg *r, int n)
{
  int i = 0;
  while (i < n)
  {
    Serial.print("cfg_reg[");
    Serial.print(i);
    Serial.print("]: { 0x");
    Serial.print(r[i].command, HEX);
    Serial.print(" | 0d");
    Serial.print(r[i].command, DEC);
    Serial.print(", 0x");
    Serial.print(r[i].param, HEX);
    Serial.print(" | 0b");
    Serial.print(r[i].param, BIN);
    Serial.println(" }");
    switch (r[i].command)
    {
    case CFG_META_SWITCH:
      // Used in legacy applications.  Ignored here.
      break;
    case CFG_META_DELAY:
      Serial.print("Delaying ");
      Serial.print(r[i].param);
      Serial.println(" ms");
      delay(r[i].param);
      break;
    case CFG_META_BURST:
      Serial.println("BURST write");
      i2c_write((unsigned char *)&r[i + 1], r[i].param);
      i += (r[i].param / 2) + 1;
      break;
    default:
      // Serial.println("Writing 1 register...");
      i2c_write((unsigned char *)&r[i], 2);
      break;
    }
    i++;
  }
}

// Read a single register
uint8_t read_register(uint8_t reg)
{
  uint8_t value = 0;
  Serial.print("reading 0x");
  Serial.print(reg, HEX);
  Serial.print(": ");

  // Step 1: Send the register address
  Wire.beginTransmission(TAC5212_I2C_ADDRESS);
  Wire.write(reg);             // Which register to read
  Wire.endTransmission(false); // Send a restart, not a stop

  // Step 2: Request 1 byte from that register
  Wire.requestFrom(TAC5212_I2C_ADDRESS, 1);
  if (Wire.available())
  {
    value = Wire.read(); // Read the byte
    Serial.print("read 0x");
    Serial.print(value, HEX);
    Serial.print(" | 0b");
    Serial.println(value, BIN);
  }
  else
  {
    Serial.println("couldn't read.");
  }

  return value;
}