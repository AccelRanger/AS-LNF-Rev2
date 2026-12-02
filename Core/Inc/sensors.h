#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>

/* ---- Sensor map (from ASFALT_REV2.ioc) ----------------------------------
 *  Name   Pin    ADC   Channel
 *  LNF1   PA2    ADC1  INP14
 *  LNF2   PA3    ADC1  INP15
 *  LNF3   PA4    ADC1  INP18
 *  LNF4   PA5    ADC1  INP19
 *  LNF5   PA6    ADC1  INP3
 *  LNF6   PA7    ADC1  INP7
 *  LNF7   PB0    ADC1  INP9
 *  LNF8   PB1    ADC1  INP5
 *  LNF9   PC4    ADC1  INP4
 *  LNF10  PC5    ADC1  INP8
 *  OBS1   PC0    ADC1  INP10
 *  OBS2   PC1    ADC1  INP11
 *  OBS3   PC2_C  ADC2  INP0   <- only reachable from ADC2 on the H7B0
 *  OBS4   PC3_C  ADC2  INP1   <- only reachable from ADC2 on the H7B0
 * ------------------------------------------------------------------------ */

#define SENSORS_NUM_LNF     10
#define SENSORS_NUM_OBS     4
#define SENSORS_ADC_MAX     4095U   /* 12-bit */
#define SENSORS_OVERSAMPLE  8       /* readings averaged per channel */

typedef struct {
  uint16_t lnf[SENSORS_NUM_LNF];    /* line sensors, left -> right as labelled */
  uint16_t obs[SENSORS_NUM_OBS];    /* obstacle sensors */
} Sensors_t;

/* Sets up ADC1 + ADC2 and runs their self-calibration. Returns 0 on success. */
int  Sensors_Init(void);

/* Reads every sensor once (blocking, about 1 ms total). */
void Sensors_ReadAll(Sensors_t *out);

#endif
