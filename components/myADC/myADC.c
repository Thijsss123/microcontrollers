#include <stdio.h>
#include "myADC.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#define ADC_CALIBRATION 1


static adc_oneshot_unit_handle_t adc1_handle;
static adc_cali_handle_t adc1_cali_handle;



static adc_oneshot_unit_init_cfg_t adc_config = {
    .unit_id = ADC_UNIT_1,
    .ulp_mode = ADC_ULP_MODE_DISABLE,
};

static adc_oneshot_chan_cfg_t channel_config = {
    .bitwidth = ADC_BITWIDTH_DEFAULT,
    .atten = ADC_ATTEN_DB_12,
};



void myADC_setup(adc_channel_t channel)
{
    // Maak ADC unit aan
    adc_oneshot_new_unit(&adc_config, &adc1_handle);

    // Configureer gekozen kanaal
    adc_oneshot_config_channel(adc1_handle, channel, &channel_config);

#if ADC_CALIBRATION
    /* Choose the calibration scheme based on target support.  
       ESP32, ESP32-S2, etc. support line fitting, while newer chips such
       as esp32c6 only support curve fitting.  Guard the code so it compiles
       regardless of the IDF target. */
#if ADC_CALI_SCHEME_LINE_FITTING_SUPPORTED
    // Line fitting configuration (ESP32 family)
    adc_cali_line_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
#if CONFIG_IDF_TARGET_ESP32
        .default_vref = 0,
#endif
    };

    adc_cali_create_scheme_line_fitting(&cali_config, &adc1_cali_handle);
#elif ADC_CALI_SCHEME_CURVE_FITTING_SUPPORTED
    // Fallback to curve fitting when line fitting is not available
    adc_cali_curve_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .chan = channel,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };

    adc_cali_create_scheme_curve_fitting(&cali_config, &adc1_cali_handle);
#else
    #warning "ADC calibration requested but no scheme is supported on this target"
#endif
#endif
}


int myADC_getRaw(adc_channel_t channel)
{
    int raw = 0;
    adc_oneshot_read(adc1_handle, channel, &raw);
    return raw;
}

int myADC_getMilliVolt(adc_channel_t channel)
{
    int raw = 0;
    int voltage = 0;

    adc_oneshot_read(adc1_handle, channel, &raw);

#if ADC_CALIBRATION
    adc_cali_raw_to_voltage(adc1_cali_handle, raw, &voltage);
    return voltage;
#else
    return raw;  // geen kalibratie
#endif
}