#include "debug_uart.h"
#include "main.h"
#include <stdio.h>

UART_HandleTypeDef hdbg;

void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
  if (huart->Instance != DBG_UART_INSTANCE) return;

  DBG_UART_CLK_ENABLE();
  DBG_UART_GPIO_CLK();

  GPIO_InitTypeDef g = {0};
  g.Pin       = DBG_UART_TX_PIN | DBG_UART_RX_PIN;
  g.Mode      = GPIO_MODE_AF_PP;
  g.Pull      = GPIO_PULLUP;
  g.Speed     = GPIO_SPEED_FREQ_LOW;
  g.Alternate = DBG_UART_AF;
  HAL_GPIO_Init(DBG_UART_GPIO_PORT, &g);
}

int DebugUart_Init(void)
{
  hdbg.Instance                    = DBG_UART_INSTANCE;
  hdbg.Init.BaudRate               = DBG_UART_BAUD;
  hdbg.Init.WordLength             = UART_WORDLENGTH_8B;
  hdbg.Init.StopBits               = UART_STOPBITS_1;
  hdbg.Init.Parity                 = UART_PARITY_NONE;
  hdbg.Init.Mode                   = UART_MODE_TX_RX;
  hdbg.Init.HwFlowCtl              = UART_HWCONTROL_NONE;
  hdbg.Init.OverSampling           = UART_OVERSAMPLING_16;
  hdbg.Init.OneBitSampling         = UART_ONE_BIT_SAMPLE_DISABLE;
  hdbg.Init.ClockPrescaler         = UART_PRESCALER_DIV1;
  hdbg.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hdbg) != HAL_OK) return -1;
  if (HAL_UARTEx_DisableFifoMode(&hdbg) != HAL_OK) return -1;

  setvbuf(stdout, NULL, _IONBF, 0);   /* print immediately, no buffering */
  return 0;
}

/* Overrides the weak _write() in syscalls.c so printf() sends the whole
 * buffer in one go. */
int _write(int file, char *ptr, int len)
{
  (void)file;
  HAL_UART_Transmit(&hdbg, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
  return len;
}
