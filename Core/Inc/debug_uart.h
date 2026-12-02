#ifndef DEBUG_UART_H
#define DEBUG_UART_H

/* Serial output for printf(). Change these lines if your USB-serial adapter
 * is wired to different pins.
 * Default: USART1, TX = PA9, RX = PA10, 115200 8N1. */
#define DBG_UART_INSTANCE      USART1
#define DBG_UART_CLK_ENABLE()  __HAL_RCC_USART1_CLK_ENABLE()
#define DBG_UART_GPIO_PORT     GPIOA
#define DBG_UART_GPIO_CLK()    __HAL_RCC_GPIOA_CLK_ENABLE()
#define DBG_UART_TX_PIN        GPIO_PIN_9
#define DBG_UART_RX_PIN        GPIO_PIN_10
#define DBG_UART_AF            GPIO_AF7_USART1
#define DBG_UART_BAUD          115200U

/* After this, printf() goes out over the UART. Returns 0 on success. */
int DebugUart_Init(void);

#endif
