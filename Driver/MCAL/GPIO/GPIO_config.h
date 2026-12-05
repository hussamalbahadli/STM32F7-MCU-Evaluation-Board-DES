/****************************************************************/
/* Author   : Hussam Ali                                        */
/* Layer    : MCAL                                              */
/* File     : GPIO_config.h                                     */
/* Target   : STM32F746ZG                                       */
/* Ref      : RM0385 - Section 6.4                              */
/****************************************************************/

#ifndef GPIO_CONFIG_H
#define GPIO_CONFIG_H

/*------------------ 01. Default Output Speed ------------------*/
/* Options: GPIO_SPEED_LOW / GPIO_SPEED_MEDIUM / GPIO_SPEED_HIGH / GPIO_SPEED_VERY_HIGH
 * Keep LOW unless a pin needs fast edges (fast SPI, SDMMC, Ethernet). */
#define GPIO_DEFAULT_SPEED  GPIO_SPEED_LOW

#endif
