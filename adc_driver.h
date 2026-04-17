#ifndef ADC_DRIVER_H
#define ADC_DRIVER_H

#include "driver/adc.h"

/* ADC configuration */
#define ADC_WIDTH ADC_WIDTH_BIT_12              // 12-bit resolution
#define ADC_ATTEN ADC_ATTEN_DB_11               // 11 dB attenuation for full-scale voltage of ~3.3V

/* ADC channels (ESP32-S3 uses ADC1 only) */
#define ADC_CH_RAW ADC_CHANNEL_6        // GPIO7
#define ADC_CH_PT100 ADC_CHANNEL_5      // GPIO6

/* Function prototypes */
void adc_driver_init(void);
int adc_read_raw(adc_channel_t channel);
float adc_read_voltage(adc_channel_t channel);
float pt100_read_temperature(void);

#endif
