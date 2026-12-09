/* add user code begin Header */
/**
  **************************************************************************
  * @file     wk_gpio.h
  * @brief    header file of work bench config
  **************************************************************************
  *
  * Copyright (c) 2025, Artery Technology, All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause
  *
  **************************************************************************
  */
/* add user code end Header */

/* define to prevent recursive inclusion -----------------------------------*/
#ifndef __WK_GPIO_H
#define __WK_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* includes -----------------------------------------------------------------------*/
//#include "at32m412_416_wk_config.h"

/* private includes -------------------------------------------------------------*/
/* add user code begin private includes */
#define OLDER_PCB   0
/* add user code end private includes */

/* exported types -------------------------------------------------------------*/
/* add user code begin exported types */

 
#if 0

/*FAN GPIO END */

#define PLASMA_GPIO_PORT    GPIOA
#define PLASMA_GPIO_PIN     GPIO_PINS_15     
        
#define NEGATIVE_GPIO_PORT    GPIOB
#define NEGATIVE_GPIO_PIN     GPIO_PINS_3 

#define I2C_T40_SDA_PORT    GPIOB
#define I2C_T40_SDA_PIN     GPIO_PINS_6

#define I2C_T40_SCL_PORT    GPIOB
#define I2C_T40_SCL_PIN     GPIO_PINS_5


#define PTC_GPIO_PORT    GPIOB
#define PTC_GPIO_PIN     GPIO_PINS_7 


#define LED_POWER_PORT    GPIOA
#define LED_POWER_PIN     GPIO_PINS_10


#define LED_1_PORT       GPIOA
#define LED_1_PIN        GPIO_PINS_9

#define KEY_POWER_GPIO_PORT        GPIOA
#define KEY_POWER_GPIO_PIN         GPIO_PINS_8

#define KEY_MODE_GPIO_PORT         GPIOB
#define KEY_MODE_GPIO_PIN          GPIO_PINS_10

#else // NEW PCB

//FAN 1 AND FAN 2
#define FAN_ADC_1_PIN      GPIO_PINS_0
#define FAN_ADC_1_GPIO_PORT    GPIOA

#define FAN_PWM_2_PIN    GPIO_PINS_6
#define FAN_PWM_2_GPIO_PORT    GPIOA

#define FAN_ADC_2_PIN    GPIO_PINS_7
#define FAN_ADC_2_GPIO_PORT    GPIOA


#define FAN_PWM_1_PIN    GPIO_PINS_4
#define FAN_PWM_1_GPIO_PORT    GPIOA


//PTC CTL GPIO
#define PTC_ADC_PIN    						GPIO_PINS_5
#define PTC_ADC_GPIO_PORT    				GPIOA

#define PTC_CTL_PIN    GPIO_PINS_7
#define PTC_CTL_GPIO_PORT    GPIOB

//

#define PKT_FLAG_PIN    GPIO_PINS_2
#define PKT_FLAG_GPIO_PORT    GPIOB

#define LT8920_RST_PIN    GPIO_PINS_10
#define LT8920_RST_GPIO_PORT    GPIOB

#define LED_POWER_PIN    					GPIO_PINS_8
#define LED_POWER_GPIO_PORT    				GPIOA

#define PLASMA_CTL_PIN    GPIO_PINS_9
#define PLASMA_CTL_GPIO_PORT    GPIOA

#define NEGATIVE_CTL_PIN    GPIO_PINS_10
#define NEGATIVE_CTL_GPIO_PORT    GPIOA

//SPI GPIO

#define SPI1_CS_PIN    					GPIO_PINS_15
#define SPI1_CS_GPIO_PORT    			GPIOA


//I2C GPIO

#define I2C_ATH30_SCL_PIN    GPIO_PINS_5
#define I2C_ATH30_SCL_GPIO_PORT    GPIOB

#define I2C_ATH30_SDA_PIN    GPIO_PINS_6
#define I2C_ATH30_SDA_GPIO_PORT    GPIOB







//light sensor GPIO 
#define LIGHT_ADC_PIN    			GPIO_PINS_1
#define LIGHT_ADC_GPIO_PORT    		GPIOA

#define DIM_PWM_PIN            		GPIO_PINS_8
#define DIM_PWM_GPIO_PORT        	GPIOB








#endif 
/* add user code end exported types */

/* exported constants --------------------------------------------------------*/
/* add user code begin exported constants */

/* add user code end exported constants */

/* exported macro ------------------------------------------------------------*/
/* add user code begin exported macro */

/* add user code end exported macro */

/* exported functions ------------------------------------------------------- */

  /* init gpio function. */
  void wk_gpio_config(void);

/* add user code begin exported functions */

/* add user code end exported functions */

#ifdef __cplusplus
}
#endif

#endif
