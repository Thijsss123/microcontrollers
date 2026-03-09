#pragma once

#include "esp_adc/adc_oneshot.h"  // for adc_channel_t

// initialize ADC unit and channel
void myADC_setup(adc_channel_t channel);

// Read raw ADC value from specified channel
int myADC_getRaw(adc_channel_t channel);

// Read ADC voltage in millivolts (requires calibration if enabled)
int myADC_getMilliVolt(adc_channel_t channel);