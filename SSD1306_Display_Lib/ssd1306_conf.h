#ifndef SSD1306_CONF_H
#define SSD1306_CONF_H

#include "stm32f4xx_hal.h"

//Select a microcontroller family
#define STM32F4

//Select Interface
//#define SSD1306_USE_I2C
#define SSD1306_USE_SPI

//SPI Configuration
#define SSD1306_SPI_PORT 			hspi2
#define SSD1306_CS_PORT 			dAo_GPIO_Port
#define SSD1306_CS_PIN				dAo_Pin
#define SSD1306_DC_PORT				dE_GPIO_Port
#define SSD1306_DC_PIN				dE_Pin
#define SSD1306_Reset_PORT		dRW_GPIO_Port
#define SSD1306_Reset_PIN			dRW_Pin

//Fonts list
#define SSD1306_INCLUDE_FONT_6x8
#define SSD1306_INCLUDE_FONT_7x10
#define SSD1306_INCLUDE_FONT_11x18
#define SSD1306_INCLUDE_FONT_16x26

//Screen config
#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64
#define SSD1306_BUFFER_SIZE SSD1306_WIDTH * SSD1306_HEIGHT / 8


// If your screen horizontal axis does not start
// in column 0 you can use this define to
// adjust the horizontal offset
// #define SSD1306_X_OFFSET

// Mirror the screen if needed
// #define SSD1306_MIRROR_VERT
// #define SSD1306_MIRROR_HORIZ

// Set inverse color if needed
// # define SSD1306_INVERSE_COLOR

#endif
