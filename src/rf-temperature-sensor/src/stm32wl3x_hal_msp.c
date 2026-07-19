/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32wl3x_hal_msp.c
  * @author  MCD Application Team
  * @brief   This file provides code for the MSP Initialization
  *          and de-Initialization codes.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN Define */

/* USER CODE END Define */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN Macro */

/* USER CODE END Macro */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* External functions --------------------------------------------------------*/
/* USER CODE BEGIN ExternalFunctions */

/* USER CODE END ExternalFunctions */

/* USER CODE BEGIN 0 */
void lowPowerIOSetup(void)
{
    HAL_PWREx_EnableGPIOPullUp(PWR_GPIO_A,
        PWR_GPIO_BIT_0 |
        PWR_GPIO_BIT_1 |
        PWR_GPIO_BIT_2 |
        PWR_GPIO_BIT_3 |
        PWR_GPIO_BIT_11 |
        PWR_GPIO_BIT_14 |
        PWR_GPIO_BIT_15);
    HAL_PWREx_EnableGPIOPullDown(PWR_GPIO_A,
        PWR_GPIO_BIT_4 |
        PWR_GPIO_BIT_5 |
        PWR_GPIO_BIT_6 |
        PWR_GPIO_BIT_7 |
        PWR_GPIO_BIT_8 |
        PWR_GPIO_BIT_9 |
        PWR_GPIO_BIT_10 |
        PWR_GPIO_BIT_12 |
        PWR_GPIO_BIT_13);

    HAL_PWREx_DisableGPIOPullDown(PWR_GPIO_B,
        PWR_GPIO_BIT_0 |
        PWR_GPIO_BIT_1 |
        PWR_GPIO_BIT_2 |
        PWR_GPIO_BIT_3 |
        PWR_GPIO_BIT_6 |
        PWR_GPIO_BIT_7 |
        PWR_GPIO_BIT_8 |
        PWR_GPIO_BIT_9 |
        PWR_GPIO_BIT_10 |
        PWR_GPIO_BIT_11 |
        PWR_GPIO_BIT_12 |
        PWR_GPIO_BIT_13 |
        PWR_GPIO_BIT_14 |
        PWR_GPIO_BIT_15);
    HAL_PWREx_EnableGPIOPullUp(PWR_GPIO_B,
        PWR_GPIO_BIT_4 |
        PWR_GPIO_BIT_5);
}
/* USER CODE END 0 */
/**
  * Initializes the Global MSP.
  */
void HAL_MspInit(void)
{

  /* USER CODE BEGIN MspInit 0 */

  /* USER CODE END MspInit 0 */

  __HAL_RCC_SYSCFG_CLK_ENABLE();

  /* System interrupt init*/

  /* USER CODE BEGIN MspInit 1 */
  lowPowerIOSetup();
  /* USER CODE END MspInit 1 */
}

/**
  * @brief LPAWUR MSP Initialization
  * This function configures the hardware resources used in this example
  * @retval None
  */
void HAL_LPAWUR_MspInit(void)
{

    /* USER CODE BEGIN LPAWUR_MspInit 0 */

    /* USER CODE END LPAWUR_MspInit 0 */

    /* Peripheral clock enable */
    if (__HAL_RCC_LPAWUR_IS_CLK_DISABLED())
    {
        /* LPAWUR Peripheral reset */
        __HAL_RCC_LPAWUR_FORCE_RESET();
        __HAL_RCC_LPAWUR_RELEASE_RESET();

        /* Enable LPAWUR peripheral clock */
        __HAL_RCC_LPAWUR_CLK_ENABLE();
    }

    /* USER CODE BEGIN LPAWUR_MspInit 1 */

    /* USER CODE END LPAWUR_MspInit 1 */
}

/**
  * @brief LPAWUR MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @retval None
  */
void HAL_LPAWUR_MspDeInit(void)
{

    /* USER CODE BEGIN LPAWUR_MspDeInit 0 */

    /* USER CODE END LPAWUR_MspDeInit 0 */

    /* Peripheral clock disable */
    __HAL_RCC_LPAWUR_CLK_DISABLE();
    __HAL_RCC_LPAWUR_FORCE_RESET();
    __HAL_RCC_LPAWUR_RELEASE_RESET();

    /* USER CODE BEGIN LPAWUR_MspDeInit 1 */

    /* USER CODE END LPAWUR_MspDeInit 1 */

}

/**
  * @brief MRSubG MSP Initialization
  * This function configures the hardware resources used in this example
  * @param hmrsubg: MRSubG handle pointer
  * @retval None
  */
void HAL_MRSubG_MspInit(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
    /* USER CODE BEGIN MRSubG_MspInit 0 */

    /* USER CODE END MRSubG_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC_WDG_SUBG_LPAWUR_LCD_LCSC;
    PeriphClkInitStruct.RTCWDGSUBGLPAWURLCDLCSCClockSelection = RCC_RTC_WDG_SUBG_LPAWUR_LCD_LCSC_CLKSOURCE_LSE;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* Peripheral clock enable */
    if (__HAL_RCC_MRSUBG_IS_CLK_DISABLED())
    {
      /* MRSUBG Peripheral reset */
      __HAL_RCC_MRSUBG_FORCE_RESET();
      __HAL_RCC_MRSUBG_RELEASE_RESET();

      /* Enable MRSUBG peripheral clock */
      __HAL_RCC_MRSUBG_CLK_ENABLE();
    }

    /* USER CODE BEGIN MRSubG_MspInit 1 */

    /* USER CODE END MRSubG_MspInit 1 */

}

/**
  * @brief MRSubG MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @param hmrsubg: MRSubG handle pointer
  * @retval None
  */
void HAL_MRSubG_MspDeInit(void)
{
    /* USER CODE BEGIN MRSubG_MspDeInit 0 */

    /* USER CODE END MRSubG_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_MRSUBG_CLK_DISABLE();
    __HAL_RCC_MRSUBG_FORCE_RESET();
    __HAL_RCC_MRSUBG_RELEASE_RESET();

    /* USER CODE BEGIN MRSubG_MspDeInit 1 */

    /* USER CODE END MRSubG_MspDeInit 1 */

}

/**
* @brief RTC MSP Initialization
* This function configures the hardware resources used in this example
* @param hrtc: RTC handle pointer
* @retval None
*/
void HAL_RTC_MspInit(RTC_HandleTypeDef* hrtc)
{
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = { 0 };
    if (hrtc->Instance == RTC)
    {
        /* USER CODE BEGIN RTC_MspInit 0 */

        /* USER CODE END RTC_MspInit 0 */

        /** Initializes the peripherals clock
        */
        PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC_WDG_SUBG_LPAWUR_LCD_LCSC;
        PeriphClkInitStruct.RTCWDGSUBGLPAWURLCDLCSCClockSelection = RCC_RTC_WDG_SUBG_LPAWUR_LCD_LCSC_CLKSOURCE_LSE;
        if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
        {
            Error_Handler();
        }

        /* Peripheral clock enable */
        __HAL_RCC_RTC_CLK_ENABLE();
        /* RTC interrupt Init */
        HAL_NVIC_SetPriority(RTC_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(RTC_IRQn);
        /* USER CODE BEGIN RTC_MspInit 1 */

        /* USER CODE END RTC_MspInit 1 */

    }

}

/**
* @brief RTC MSP De-Initialization
* This function freeze the hardware resources used in this example
* @param hrtc: RTC handle pointer
* @retval None
*/
void HAL_RTC_MspDeInit(RTC_HandleTypeDef* hrtc)
{
    if (hrtc->Instance == RTC)
    {
        /* USER CODE BEGIN RTC_MspDeInit 0 */

        /* USER CODE END RTC_MspDeInit 0 */
          /* Peripheral clock disable */
        __HAL_RCC_RTC_CLK_DISABLE();

        /* RTC interrupt DeInit */
        HAL_NVIC_DisableIRQ(RTC_IRQn);
        /* USER CODE BEGIN RTC_MspDeInit 1 */

        /* USER CODE END RTC_MspDeInit 1 */
    }

}

/**
* @brief CRYP MSP Initialization
* This function configures the hardware resources used in this example
* @param hcryp: CRYP handle pointer
* @retval None
*/
void HAL_CRYP_MspInit(CRYP_HandleTypeDef* hcryp)
{
    if (hcryp->Instance == AES)
    {
        /* USER CODE BEGIN AES_MspInit 0 */

        /* USER CODE END AES_MspInit 0 */
          /* Peripheral clock enable */
        __HAL_RCC_AES_CLK_ENABLE();
        /* AES interrupt Init */
        HAL_NVIC_SetPriority(AES_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(AES_IRQn);
        /* USER CODE BEGIN AES_MspInit 1 */
        HAL_NVIC_SetPriority(AES_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(AES_IRQn);
        /* USER CODE END AES_MspInit 1 */

    }

}

/**
* @brief CRYP MSP De-Initialization
* This function freeze the hardware resources used in this example
* @param hcryp: CRYP handle pointer
* @retval None
*/
void HAL_CRYP_MspDeInit(CRYP_HandleTypeDef* hcryp)
{
    if (hcryp->Instance == AES)
    {
        /* USER CODE BEGIN AES_MspDeInit 0 */

        /* USER CODE END AES_MspDeInit 0 */
          /* Peripheral clock disable */
        __HAL_RCC_AES_CLK_DISABLE();

        /* AES interrupt DeInit */
        HAL_NVIC_DisableIRQ(AES_IRQn);
        /* USER CODE BEGIN AES_MspDeInit 1 */
        /* Disable CRYP Interrupt */
        HAL_NVIC_DisableIRQ(AES_IRQn);
        /* USER CODE END AES_MspDeInit 1 */
    }

}

/**
* @brief RNG MSP Initialization
* This function configures the hardware resources used in this example
* @param hrng: RNG handle pointer
* @retval None
*/
void HAL_RNG_MspInit(RNG_HandleTypeDef* hrng)
{
    if (hrng->Instance == RNG)
    {
        /* USER CODE BEGIN RNG_MspInit 0 */

        /* USER CODE END RNG_MspInit 0 */
          /* Peripheral clock enable */
        __HAL_RCC_RNG_CLK_ENABLE();
        /* USER CODE BEGIN RNG_MspInit 1 */

        /* USER CODE END RNG_MspInit 1 */

    }

}

/**
* @brief RNG MSP De-Initialization
* This function freeze the hardware resources used in this example
* @param hrng: RNG handle pointer
* @retval None
*/
void HAL_RNG_MspDeInit(RNG_HandleTypeDef* hrng)
{
    if (hrng->Instance == RNG)
    {
        /* USER CODE BEGIN RNG_MspDeInit 0 */

        /* USER CODE END RNG_MspDeInit 0 */
          /* Peripheral clock disable */
        __HAL_RCC_RNG_CLK_DISABLE();
        /* USER CODE BEGIN RNG_MspDeInit 1 */

          /* Enable RNG reset state */
        __HAL_RCC_RNG_FORCE_RESET();

        /* Release RNG from reset state */
        __HAL_RCC_RNG_RELEASE_RESET();

        /* USER CODE END RNG_MspDeInit 1 */
    }

}

/**
* @brief TIM_Base MSP Initialization
* This function configures the hardware resources used in this example
* @param htim_base: TIM_Base handle pointer
* @retval None
*/
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim_base)
{
    if (htim_base->Instance == TIM2)
    {
        /* USER CODE BEGIN TIM2_MspInit 0 */

        /* USER CODE END TIM2_MspInit 0 */
          /* Peripheral clock enable */
        __HAL_RCC_TIM2_CLK_ENABLE();
        /* TIM2 interrupt Init */
        HAL_NVIC_SetPriority(TIM2_IRQn, 3, 0);
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
        /* USER CODE BEGIN TIM2_MspInit 1 */

        /* USER CODE END TIM2_MspInit 1 */

    }

}

/**
* @brief TIM_Base MSP De-Initialization
* This function freeze the hardware resources used in this example
* @param htim_base: TIM_Base handle pointer
* @retval None
*/
void HAL_TIM_Base_MspDeInit(TIM_HandleTypeDef* htim_base)
{
    if (htim_base->Instance == TIM2)
    {
        /* USER CODE BEGIN TIM2_MspDeInit 0 */

        /* USER CODE END TIM2_MspDeInit 0 */
          /* Peripheral clock disable */
        __HAL_RCC_TIM2_CLK_DISABLE();

        /* TIM2 interrupt DeInit */
        HAL_NVIC_DisableIRQ(TIM2_IRQn);
        /* USER CODE BEGIN TIM2_MspDeInit 1 */

        /* USER CODE END TIM2_MspDeInit 1 */
    }

}


/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
