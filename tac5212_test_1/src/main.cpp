#include "globals.h"
#include "utils.h"
#include "registers.h"

// #include <Record_2_Output_2_Gain_Increased.h>

// #include <driver/i2s.h>

// Datasheet info:
// ADDR Setting     | Mode  | Device Address (7-bit)  | Device Address (8-bit)
// ---------------------------------------------------------------------------
// Short to Ground: | I²C   | 0x50                    | 0xA0
// -> The Wire library uses 7-bit addresses throughout.
#define TAC5212_I2C_ADDRESS 0x50

// Audio Tools Stuff
AudioInfo info(48000, 2, 32);
SineWaveGenerator<int32_t> sineWave(32000);    // subclass of SoundGenerator with max amplitude of 32000
GeneratedSoundStream<int32_t> sound(sineWave); // Stream generated from sine wave
I2SStream out;
StreamCopy copier(out, sound); // copies sound into i2s

long last_loop_time = 0;
long time_since_last_loop = 0;
long loop_start_time = 0;
long loop_end_time = 0;
long loop_duration_time = 0;
long now = 0;
long last_task_time = 0;
long task_count = 0;
long last_frequency_change = 0;
long frequency_change_count = 0;
long last_analog_read = 0;

long last_volume_switch = 0;
long volume_Switch_count = 0;
int volume_minimum = 100;
int volume_maximum = 256;
int volume = volume_maximum;

void setup()
{
  Wire.begin(); // I2C starten (SDA, SCL automatisch oder per Parameter definierbar)
  Serial.begin(115200);

  Serial.print("Starting Setup... Time: ");
  Serial.println(millis());
  AudioToolsLogger.begin(Serial, AudioToolsLogLevel::Warning);

  // start I2S
  Serial.println("starting I2S...");
  auto config = out.defaultConfig(TX_MODE);
  config.copyFrom(info);
  // config.i2s_format = I2S_STD_FORMAT;
  // config.is_master = true;
  // config.port_no = 0;
  config.pin_bck = 26;
  config.pin_ws = 18;
  config.pin_data = 19;
  out.begin(config);

  // Setup sine wave
  sineWave.begin(info, 1000);
  Serial.println("started...");

  // ----- SCANNE VERFÜGBARE ADRESSEN ----- START
  int gefundene_adressen = 0;
  Serial.println("I2C-Scanner startet...");
  for (byte address = 1; address < 127; address++)
  {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0)
    {
      gefundene_adressen += 1;
      Serial.print("I2C-Gerät gefunden bei 0x");
      Serial.println(address, HEX);
    }
    delay(10);
  }
  Serial.println("Scan beendet.");
  if (gefundene_adressen == 0)
  {
    Serial.println("WARNUNG: KEINE VERFÜGBAREN TARGET ADRESSEN GEFUNDEN!");
  }
  // ----- SCANNE VERFÜGBARE ADRESSEN ----- ENDE

  Serial.print("Time: ");
  Serial.println(millis());
  Serial.print("verwendete Adresse: 0x");
  Serial.println(TAC5212_I2C_ADDRESS, HEX);

  // ----- SCHREIBE KONFIGURATION ----- START

  Serial.println("Reset TAC5212");
  transmit_registers(software_reset, sizeof(software_reset) / sizeof(software_reset[0]));
  Serial.println("Konfiguration: aktiviere Input ch1, output ch 1+2, PASI zu I²S, 32 Bit");
  transmit_registers(config_enable_in_ch1_out_ch1_2_pasi_i2s_32bit, sizeof(config_enable_in_ch1_out_ch1_2_pasi_i2s_32bit) / sizeof(config_enable_in_ch1_out_ch1_2_pasi_i2s_32bit[0]));
  // Serial.println("Bandpassfilter Frequenz 1000Hz, Bandbreite 200Hz");
  // transmit_registers(DAC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200, sizeof(DAC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200) / sizeof(DAC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200[0]));
  // Serial.println("Aktiviere Loopback...");
  // transmit_registers(DAC_ch1_mixer_output_loopback_1, sizeof(DAC_ch1_mixer_output_loopback_1) / sizeof(DAC_ch1_mixer_output_loopback_1[0]));
  Serial.println("Set Signal Generator to 1000Hz");
  transmit_registers(DAC_beep_generator_1000Hz, sizeof(DAC_beep_generator_1000Hz) / sizeof(DAC_beep_generator_1000Hz[0]));
  Serial.println("DAC Activate Signal Generator on Channel 1 and 2");
  transmit_registers(DAC_ch1_ch2_signal_generator_activate, sizeof(DAC_ch1_ch2_signal_generator_activate) / sizeof(DAC_ch1_ch2_signal_generator_activate[0]));
  // Serial.println("DAC ch1 activate signal output");
  // transmit_registers(DAC_ch1_mixer_signal_generator_activate, sizeof(DAC_ch1_mixer_signal_generator_activate) / sizeof(DAC_ch1_mixer_signal_generator_activate[0]));
  Serial.println("DAC Output Channel Mono Single-Ended OUT1M, OUT2P");
  transmit_registers(DAC_Output_Config_Mono_Single_Ended_OUT1M_OUT2P, sizeof(DAC_Output_Config_Mono_Single_Ended_OUT1M_OUT2P) / sizeof(DAC_Output_Config_Mono_Single_Ended_OUT1M_OUT2P[0]));

  // // ADC ch1 Volume Control 8bit; Mute 0x00; Minimum = -80dB, 0x01; Maximum = +47dB, 0xff; Neutral = 0, 0xa1|161
  // cfg_reg ADC_ch1_volume[] = {
  //     { 254, 10 }, // Delay 10ms
  //     { 0x00, 0x00 }, // Switch to page 0
  //     { 0x52, (161 + 24) }, // DAC Channel 1A configuration register 0 -- increase Volume
  //     { 254, 10 }, // Delay 10ms
  // };
  // Serial.println("ADC ch1 Input Volume Control");
  // transmit_registers(ADC_ch1_volume, sizeof(ADC_ch1_volume) / sizeof(ADC_ch1_volume[0]));

  // // DAC ch1 Volume Control 8bit; Mute 0x00; Minimum = -100dB, 0x01; Maximum = +27dB, 0xff; Neutral = 0, 0xc9|201
  // cfg_reg DAC_ch1_volume[] = {
  //     { 254, 10 }, // Delay 10ms
  //     { 0x00, 0x00 }, // Switch to page 0
  //     { 0x67, (201 + 54) }, // DAC Channel 1A configuration register 0 -- increase Volume
  //     { 254, 10 }, // Delay 10ms
  // };
  // Serial.println("DAC ch1 Input Volume Control");
  // transmit_registers(DAC_ch1_volume, sizeof(DAC_ch1_volume) / sizeof(DAC_ch1_volume[0]));

  // // TAC AKTIVIEREN
  Serial.println("Power up");
  transmit_registers(power_up, sizeof(power_up) / sizeof(power_up[0]));

  Serial.println("Konfiguration abgeschlossen.");
  // ----- SCHREIBE KONFIGURATION ----- ENDE

  // ----- Reading registers --- START -----
  Serial.println("----- READING REGISTERS -----");
  Serial.println("----- Power Status -----");
  read_register(0x02); // B0P0: Device miscellaneous configuration register
  Serial.println("----- Channels enabled -----");
  read_register(0x76); // B0P0: CH_EN Channel enable configuration register
  read_register(0x78); // B0P0: PWR_CFG Power up configuration register
  Serial.println("----- ASI Configuration -----");
  read_register(0x1a); // B0P0: This register is the ASI configuration register 0. --- I²S Mode [7:6], 32 Word length [5:4], standard
  Serial.println("----- Clock configuration register -----");
  read_register(0x32); // B0P0: Clock configuration register 0 - xxxxxx|x|x - PASI sample rate
  read_register(0x33); // B0P0: Clock configuration register 1 - 000000|0|1 - reserved
  read_register(0x34); // B0P0: Clock configuration register 2
  Serial.println("----- Clock error and status register -----");
  read_register(0x3c); // B0P0: Clock error and status register 0
  Serial.println("3d = 7: PASI bclk fsync Err; 5: CCLK fsync Err; 4: PASI FS rate change or halt Err");
  read_register(0x3d); // B0P0: Clock error and status register 1
  Serial.println("----- Clock ratio detection register -----");
  Serial.println("3e = 010100|xx = PASI Sample Rate 48kHz detected");
  read_register(0x3e); // B0P0: Clock ratio detection register 0 - PASI
  read_register(0x3f); // B0P0: Clock ratio detection register 1 - SASI
  read_register(0x40); // B0P0: Clock ratio detection register 2 - PASI
  read_register(0x41); // B0P0: Clock ratio detection register 3 - SASI

  // Serial.println("----- DAC Channel 1 Loopback config -----");
  // cfg_reg switch_page_17[] = {{254, 10}, {00, 17}, {254, 10}};
  // transmit_registers(switch_page_17, sizeof(switch_page_17) / sizeof(switch_page_17[0]));
  // read_register(0x58); // SC DAC MIXER, ADC Loopback CH1 to RDAC coefficient byte[15:8]
  // read_register(0x59); // SC DAC MIXER, ADC Loopback CH1 to RDAC coefficient byte[7:0]
  // read_register(0x5a); // SC DAC MIXER, ADC Loopback CH1 to LDAC coefficient byte[15:8]
  // read_register(0x5b); // SC DAC MIXER, ADC Loopback CH1 to LDAC coefficient byte[7:0]
  // cfg_reg switch_page_0[] = {{254, 10}, {00, 0}, {254, 10}};
  // transmit_registers(switch_page_0, sizeof(switch_page_0) / sizeof(switch_page_0[0]));

  Serial.println("----- DAC Channel 1+1 signal config -----");
  cfg_reg switch_page_17[] = {{254, 10}, {00, 17}, {254, 10}};
  transmit_registers(switch_page_17, sizeof(switch_page_17) / sizeof(switch_page_17[0]));
  read_register(0x68); // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[15:8]
  read_register(0x69); // SC DAC MIXER, Signal Generator CH1 to RDAC coefficient byte[7:0]
  read_register(0x6a); // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[15:8]
  read_register(0x6b); // SC DAC MIXER, Signal Generator CH1 to LDAC coefficient byte[7:0]
  cfg_reg switch_page_0[] = {{254, 10}, {00, 0}, {254, 10}};
  transmit_registers(switch_page_0, sizeof(switch_page_0) / sizeof(switch_page_0[0]));

  // ----- Reading registers --- END -----

  // static uint32_t dummy_data[256] = {0};
  // size_t bytes_written;
  // i2s_write(I2S_NUM_0, dummy_data, sizeof(dummy_data), &bytes_written, portMAX_DELAY);

  Serial.print("Ending Setup... Time: ");
  Serial.println(millis());
  last_loop_time = millis();
  last_task_time = millis();
  last_frequency_change = millis();
  last_volume_switch = millis();
  last_analog_read = millis();
}

void loop()
{

  copier.copy();

  // if (millis() - last_analog_read > 1)
  // {
  last_analog_read = millis();

  int RMS_1 = analogRead(39);
  int RMS_2 = analogRead(35);

  // // Output für Python Plotter
  // // Serial.print("RMS values Read; v1=");
  // Serial.print(RMS_1);
  // // Serial.print("\tv2=");
  // Serial.print(",");
  // Serial.println(RMS_2);

  // Output für Arduino Serial Plotter
  Serial.print("min:2500,");
  Serial.print("max:3500,");
  Serial.print("v1:");
  Serial.print(RMS_1);
  // Serial.print("\tv2=");
  Serial.print(",v2:");
  Serial.println(RMS_2);
  // }

  // loop_end_time = millis();
  // loop_duration_time = loop_end_time - loop_start_time;
  // Serial.print("loop time, copier.copy(): ");
  // Serial.println(loop_duration_time);

  // // ----- SWITCH MCU GENERATED SINE WAVE FREQUENCY ----- START -----
  // if (millis() - last_frequency_change > 1000)  {
  //   last_frequency_change = millis();
  //   switch (frequency_change_count%3)
  //   {
  //     case 0:
  //     Serial.println("Changing generated Sine Wave Frequency to 10kHz");
  //     sineWave.setFrequency(10000);
  //     break;
  //     case 1:
  //     Serial.println("Changing generated Sine Wave Frequency to 1kHz");
  //     sineWave.setFrequency(1000);
  //     break;
  //     case 2:
  //     Serial.println("Changing generated Sine Wave Frequency to 400Hz");
  //     sineWave.setFrequency(400);
  //     break;
  //     default:
  //     break;
  //   }
  //   frequency_change_count++;
  // }
  // // ----- SWITCH MCU GENERATED SINE WAVE FREQUENCY ----- END -----

  if (millis() - last_task_time >= 5000)
  {
    long task_start = millis();
    // Serial.println("Doing stuff every few seconds");

    // ----- CHANGE OUTPUT VOLUME ----- START -----

    // DAC Volume Control 8bit; 0.5dB steps; Mute 0x00; Minimum = -100dB, 0x01; Maximum = +27dB, 0xff; Neutral = 0, 0xc9|201
    cfg_reg DAC_volume[] = {
        {0x00, 0x00},     // Switch to page 0
        {0x69, (volume)}, // DAC OUT1M - (CH1) - Volume
        {0x6e, (volume)}, // DAC OUT2P - (CH2) - Volume
                          // {254, 2},         // Delay 2ms
    };
    Serial.print("DAC Output Volume Control: ");
    Serial.println((float)volume / 2);
    transmit_registers(DAC_volume, sizeof(DAC_volume) / sizeof(DAC_volume[0]));
    // volume_Switch_count++;
    volume -= 6;
    if (volume > volume_maximum)
    {
      volume = volume_minimum;
    }
    if (volume < volume_minimum)
    {
      volume = volume_maximum;
    }
    // ----- CHANGE OUTPUT VOLUME ----- END -----

    // // ----- SWITCH BIQUAD BANDPASS FILTERS ----- START -----
    // switch (task_count%4)
    // {
    // case 0:
    //   Serial.println("Power Down");
    //   transmit_registers(power_down, sizeof(power_down) / sizeof(power_down[0]));
    //   Serial.println("Bandpassfilter Frequenz 10kHz, Bandbreite 2kHz");
    //   transmit_registers(ADC_ch_1_biquad_1_bandpass_frequency_10kHz_bandwidth_2kHz, sizeof(ADC_ch_1_biquad_1_bandpass_frequency_10kHz_bandwidth_2kHz) / sizeof(ADC_ch_1_biquad_1_bandpass_frequency_10kHz_bandwidth_2kHz[0]));
    //   Serial.println("Power up");
    //   transmit_registers(power_up, sizeof(power_up) / sizeof(power_up[0]));
    //   break;
    // case 1:
    //   Serial.println("Power Down");
    //   transmit_registers(power_down, sizeof(power_down) / sizeof(power_down[0]));
    //   Serial.println("Bandpassfilter Frequenz 1000Hz, Bandbreite 200Hz");
    //   transmit_registers(ADC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200, sizeof(ADC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200) / sizeof(ADC_ch_1_biquad_1_bandpass_frequency_1000_bandwidth_200[0]));
    //   Serial.println("Power up");
    //   transmit_registers(power_up, sizeof(power_up) / sizeof(power_up[0]));
    //   break;
    // case 2:
    //   Serial.println("Power Down");
    //   transmit_registers(power_down, sizeof(power_down) / sizeof(power_down[0]));
    //   Serial.println("Bandpassfilter Frequenz 400Hz, Bandbreite 100Hz");
    //   transmit_registers(ADC_ch_1_biquad_1_bandpass_frequency_400_bandwidth_100, sizeof(ADC_ch_1_biquad_1_bandpass_frequency_400_bandwidth_100) / sizeof(ADC_ch_1_biquad_1_bandpass_frequency_400_bandwidth_100[0]));
    //   Serial.println("Power up");
    //   transmit_registers(power_up, sizeof(power_up) / sizeof(power_up[0]));
    //   break;
    // case 3:
    //   Serial.println("Power Down");
    //   transmit_registers(power_down, sizeof(power_down) / sizeof(power_down[0]));
    //   Serial.println("Bandpassfilter Allpass");
    //   transmit_registers(ADC_ch_1_biquad_1_allpass, sizeof(ADC_ch_1_biquad_1_allpass) / sizeof(ADC_ch_1_biquad_1_allpass[0]));
    //   Serial.println("Power up");
    //   transmit_registers(power_up, sizeof(power_up) / sizeof(power_up[0]));
    //   break;
    // default:
    //   Serial.println("not really doing the task...");
    //   break;
    // }

    // Serial.println("----- READ WRITTEN BIQUAD VALUES -----");
    // cfg_reg switch_page_16[] = {{254, 10}, { 00, 16}, {254, 10}};
    // transmit_registers(switch_page_16, sizeof(switch_page_16) / sizeof(switch_page_16[0]));
    // read_register(0x08);
    // read_register(0x09);
    // read_register(0x0A);
    // read_register(0x0B);
    // read_register(0x0C);
    // read_register(0x0D);
    // read_register(0x0E);
    // read_register(0x0F);
    // read_register(0x10);
    // read_register(0x11);
    // read_register(0x12);
    // read_register(0x13);
    // read_register(0x14);
    // read_register(0x15);
    // read_register(0x16);
    // read_register(0x17);
    // read_register(0x18);
    // read_register(0x19);
    // read_register(0x1A);
    // read_register(0x1B);
    // cfg_reg switch_page_0[] = {{254, 10}, { 00, 0}, {254, 10}};
    // transmit_registers(switch_page_0, sizeof(switch_page_0) / sizeof(switch_page_0[0]));
    // // ----- SWITCH BIQUAD BANDPASS FILTERS ----- END -----

    // // ----- SWITCH SIGNAL GENERATOR ----- START -----
    // switch (task_count%9)
    // {
    // case 0:
    //   Serial.println("switch signal generator to 1000Hz");
    //   transmit_registers(DAC_beep_generator_1000Hz, sizeof(DAC_beep_generator_1000Hz) / sizeof(DAC_beep_generator_1000Hz[0]));
    //   break;
    // case 1:
    //   Serial.println("switch signal generator to 800Hz");
    //   transmit_registers(DAC_beep_generator_800Hz, sizeof(DAC_beep_generator_800Hz) / sizeof(DAC_beep_generator_800Hz[0]));
    //   break;
    // case 2:
    //   Serial.println("switch signal generator to 630Hz");
    //   transmit_registers(DAC_beep_generator_630Hz, sizeof(DAC_beep_generator_630Hz) / sizeof(DAC_beep_generator_630Hz[0]));;
    //   break;
    // case 3:
    //   Serial.println("switch signal generator to 500Hz");
    //   transmit_registers(DAC_beep_generator_500Hz, sizeof(DAC_beep_generator_500Hz) / sizeof(DAC_beep_generator_500Hz[0]));;
    //   break;
    // case 4:
    //   Serial.println("switch signal generator to 400Hz");
    //   transmit_registers(DAC_beep_generator_400Hz, sizeof(DAC_beep_generator_400Hz) / sizeof(DAC_beep_generator_400Hz[0]));;
    //   break;
    // case 5:
    //   Serial.println("switch signal generator to 315Hz");
    //   transmit_registers(DAC_beep_generator_315Hz, sizeof(DAC_beep_generator_315Hz) / sizeof(DAC_beep_generator_315Hz[0]));;
    //   break;
    // case 6:
    //   Serial.println("switch signal generator to 100Hz");
    //   transmit_registers(DAC_beep_generator_100Hz, sizeof(DAC_beep_generator_100Hz) / sizeof(DAC_beep_generator_100Hz[0]));;
    //   break;
    // case 7:
    //   Serial.println("turn off signal output");
    //   transmit_registers(DAC_ch1_mixer_signal_generator_deactivate, sizeof(DAC_ch1_mixer_signal_generator_deactivate) / sizeof(DAC_ch1_mixer_signal_generator_deactivate[0]));;
    //   break;
    // case 8:
    //   Serial.println("turn on signal output");
    //   transmit_registers(DAC_ch1_mixer_signal_generator_activate, sizeof(DAC_ch1_mixer_signal_generator_activate) / sizeof(DAC_ch1_mixer_signal_generator_activate[0]));;
    //   break;
    // default:
    //   Serial.println("not really doing the task...");
    //   break;
    // }
    // // ----- SWITCH SIGNAL GENERATOR ----- END -----

    last_task_time = millis();
    // Serial.print("task time: ");
    // Serial.println(last_task_time - task_start);
    // Serial.print("task count: ");
    // Serial.println(++task_count);
    // ----- END OF TASK -----
  }
  // ----- END OF LOOP -----
  // delay(1);
}
