#include "sensors.h"
#include "main.h"

ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;

typedef struct {
  ADC_HandleTypeDef *adc;
  uint32_t           channel;
} SensorChan_t;

static const SensorChan_t lnfMap[SENSORS_NUM_LNF] = {
  { &hadc1, ADC_CHANNEL_14 },  /* LNF1  PA2 */
  { &hadc1, ADC_CHANNEL_15 },  /* LNF2  PA3 */
  { &hadc1, ADC_CHANNEL_18 },  /* LNF3  PA4 */
  { &hadc1, ADC_CHANNEL_19 },  /* LNF4  PA5 */
  { &hadc1, ADC_CHANNEL_3  },  /* LNF5  PA6 */
  { &hadc1, ADC_CHANNEL_7  },  /* LNF6  PA7 */
  { &hadc1, ADC_CHANNEL_9  },  /* LNF7  PB0 */
  { &hadc1, ADC_CHANNEL_5  },  /* LNF8  PB1 */
  { &hadc1, ADC_CHANNEL_4  },  /* LNF9  PC4 */
  { &hadc1, ADC_CHANNEL_8  },  /* LNF10 PC5 */
};

static const SensorChan_t obsMap[SENSORS_NUM_OBS] = {
  { &hadc1, ADC_CHANNEL_10 },  /* OBS1  PC0   */
  { &hadc1, ADC_CHANNEL_11 },  /* OBS2  PC1   */
  { &hadc2, ADC_CHANNEL_0  },  /* OBS3  PC2_C */
  { &hadc2, ADC_CHANNEL_1  },  /* OBS4  PC3_C */
};

/* Pins are already set to analog mode by MX_GPIO_Init(), so only the
 * ADC clock is needed here. */
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
  (void)hadc;
  __HAL_RCC_ADC12_CLK_ENABLE();
}

static int adcInit(ADC_HandleTypeDef *h, ADC_TypeDef *inst)
{
  h->Instance                      = inst;
  h->Init.ClockPrescaler           = ADC_CLOCK_ASYNC_DIV4;    /* 64 MHz HSI / 4 = 16 MHz */
  h->Init.Resolution               = ADC_RESOLUTION_12B;
  h->Init.ScanConvMode             = ADC_SCAN_DISABLE;
  h->Init.EOCSelection             = ADC_EOC_SINGLE_CONV;
  h->Init.LowPowerAutoWait         = DISABLE;
  h->Init.ContinuousConvMode       = DISABLE;
  h->Init.NbrOfConversion          = 1;
  h->Init.DiscontinuousConvMode    = DISABLE;
  h->Init.ExternalTrigConv         = ADC_SOFTWARE_START;
  h->Init.ExternalTrigConvEdge     = ADC_EXTERNALTRIGCONVEDGE_NONE;
  h->Init.ConversionDataManagement = ADC_CONVERSIONDATA_DR;
  h->Init.Overrun                  = ADC_OVR_DATA_OVERWRITTEN;
  h->Init.LeftBitShift             = ADC_LEFTBITSHIFT_NONE;
  h->Init.OversamplingMode         = DISABLE;

  if (HAL_ADC_Init(h) != HAL_OK) return -1;
  if (HAL_ADCEx_Calibration_Start(h, ADC_CALIB_OFFSET_LINEARITY,
                                  ADC_SINGLE_ENDED) != HAL_OK) return -1;
  return 0;
}

int Sensors_Init(void)
{
  /* ADC kernel clock = per_ck, which defaults to the 64 MHz HSI. */
  RCC_PeriphCLKInitTypeDef clk = {0};
  clk.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  clk.AdcClockSelection    = RCC_ADCCLKSOURCE_CLKP;
  if (HAL_RCCEx_PeriphCLKConfig(&clk) != HAL_OK) return -1;

  if (adcInit(&hadc1, ADC1) != 0) return -1;
  if (adcInit(&hadc2, ADC2) != 0) return -1;
  return 0;
}

static uint16_t readOnce(const SensorChan_t *c)
{
  ADC_ChannelConfTypeDef cfg = {0};
  cfg.Channel      = c->channel;
  cfg.Rank         = ADC_REGULAR_RANK_1;
  /* The TCRT5000s sit behind 10k pull-ups, so give the ADC a long sample
   * window (387.5 cycles at 16 MHz is about 24 us). */
  cfg.SamplingTime = ADC_SAMPLETIME_387CYCLES_5;
  cfg.SingleDiff   = ADC_SINGLE_ENDED;
  cfg.OffsetNumber = ADC_OFFSET_NONE;
  cfg.Offset       = 0;
  if (HAL_ADC_ConfigChannel(c->adc, &cfg) != HAL_OK) return 0xFFFF;

  uint32_t sum = 0;
  for (int i = 0; i < SENSORS_OVERSAMPLE; i++) {
    HAL_ADC_Start(c->adc);
    if (HAL_ADC_PollForConversion(c->adc, 5) != HAL_OK) {
      HAL_ADC_Stop(c->adc);
      return 0xFFFF;               /* shows up as 65535 in the log */
    }
    sum += HAL_ADC_GetValue(c->adc);
  }
  HAL_ADC_Stop(c->adc);
  return (uint16_t)(sum / SENSORS_OVERSAMPLE);
}

void Sensors_ReadAll(Sensors_t *out)
{
  for (int i = 0; i < SENSORS_NUM_LNF; i++) out->lnf[i] = readOnce(&lnfMap[i]);
  for (int i = 0; i < SENSORS_NUM_OBS; i++) out->obs[i] = readOnce(&obsMap[i]);
}
