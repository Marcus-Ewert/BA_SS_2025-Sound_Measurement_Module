# BA_SS_2025-Sound_Measurement_Module
Repository for my code produced for my second attempt of my bachelor thesis. The goal was to create a module for a modular sensor-platform, to record sound pressure levels in different bandwidths within the spectrum of human hearing.

Because of difficulties with the hardware, and the requirement to go deeper into electronics and audio engineering, as well as a late arrival of the final hardware, the project could not be finished according to the initial plan.

Ultimately I tested the intended approach, creating a characterisation of the used hardware, and enabling better future development.

With this project I finished my studies of "Digitalisierung und Informationsmanagement" at the Hochschule für Technik (HfT) Stuttgart.

# Description

This project was intended to create a sound measurement module for an existing environmental surveillance platform at the HfT, using available hardware.

An early candidate was the [Digital Noise Measurement Platform](https://sensor.community/de/sensors/dnms/) by the [OK Lab Stuttgart](https://codefor.de/stuttgart/), but for availabilty and suitability (power consumption) reasons, it was switched to a new design using the [TAC5212](https://www.ti.com/product/TAC5212), specifically its [Evaluation Module](https://www.ti.com/tool/TAC5212EVM-K).

![Digital Noise Measurement Platform](./Pictures/TAC5212EVM%20Board%20Picture%202%20clean.png)

This Chip would filter an incoming sound signal with different bandpass-filters, and output it as an analog signal again.
The next station is another IC (AD736JN), which turns the signal to a RMS DC output.

![Analog to RMS board](./Pictures/RMS_Platine_von_oben.jpg)

This RMS Value in turn gets read by the ADC of the MCU (ESP32-WROOM-32).

![Test arrangement](./Pictures/RMS_Signal_Test_2_Poti_Steuerung_über_Laptop.jpg)

The Hardware then got tested by generating different test signals from the TAC5212, and plotting the values read by the MCU on a serial plotter using candles.

![Serial Plot of Sound Test values](./Pictures/RMS_Test_10s_Intervalle_dB_aus_27_24_18_12_6_0_-6_-12_-18_-24_-30.png)