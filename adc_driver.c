#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "adc_driver.h"

/*------------------- ADC INITIALIZATION -----------------*/
void adc_driver_init(void)
{
    adc1_config_width(ADC_WIDTH);                           // Configure ADC resolution 
    adc1_config_channel_atten(ADC_CH_RAW, ADC_ATTEN);       // Configure attenuation for raw ADC channel
    adc1_config_channel_atten(ADC_CH_PT100, ADC_ATTEN);     // Configure attenuation for PT100 channel
}

/*-------------------- ADC RAW VALUE ----------------*/
int adc1_read_raw(adc1_channel_t channel)                   // Read raw ADC value from specified channel 
{
    return adc1_get_raw(channel);                           // Return raw ADC value for the given channel
}

/*--------------------   ADC VOLTAGE ------------------*/
float adc1_read_voltage(adc1_channel_t channel)             // Read voltage from specified ADC channel
{
    int adc_raw = adc1_get_raw(channel);                    // Get raw ADC value for the specified channel
    return (adc_raw * 3.1) / 4095.0;                        // Convert raw ADC value to voltage (assuming 3.1V reference and 12-bit resolution)
}

/*------------------- PT100 TEMPERATURE --------------------*/
float pt100_read_temperature(void)                          // Read temperature from PT100 sensor connected to ADC
{
    int adc_raw;                                            // Variable for raw ADC value from PT100 channel
    float voltage, r_pt100, temperature;                    // Variables for raw ADC value, voltage, PT100 resistance, and calculated temperature

    adc_raw = adc1_get_raw(ADC_CH_PT100);                   // Get raw ADC value from PT100 channel           

    voltage = (adc_raw * 3.1) / 4095.0;                     // Convert raw ADC value to voltage (assuming 3.1V reference and 12-bit resolution)

    /* PT100 resistance calculation (voltage divider) */
    r_pt100 = (voltage * 100.0) / (2.93 - voltage);         // Calculate PT100 resistance using voltage divider formula (assuming 100Ω reference resistor and 2.93V supply)

    /* Temperature calculation (0–100°C approx) */
    temperature = (r_pt100 - 100.0) / 0.39; // PT100_ALPHA = 0.385

    return temperature;
}