#include "main.h"

UART_HandleTypeDef huart1;
PWR_DEEPSTOPTypeDef sConfigDEEPSTOP;
RTC_HandleTypeDef hrtc;
RNG_HandleTypeDef hrng;
TIM_HandleTypeDef htim2;

SLPAWUR_RFConfig LPAWUR_RadioInitStruct;
SLPAWUR_FrameInit LPAWUR_FrameInitStruct;

SMRSubGConfig_t MRSUBG_RadioInitStruct;
MRSubG_PcktBasicFields_t MRSUBG_PacketSettingsStruct;

static volatile uint8_t evt = 0;

static uint8_t counter = 0;
static uint8_t targetCounter = 10;

static uint8_t txCycles = 0;
#define MAX_TX_CYCLES (3)

#define MSG_SIZE (8)
static uint8_t radioData[MSG_SIZE] = { 'H', 'e', 'l', 'l', 'o', ' ', ':', '3' };

#define RTC_ASYNCH_PREDIV 0x7F
#define RTC_SYNCH_PREDIV  0x00F9

#define TIM_PRESCALER_VALUE (uint32_t)(((SystemCoreClock) / (10)) - 1)

#define LPAWUR_PAYLOAD_LEN 7
uint8_t LPAWUR_Payload[8];

static void SystemClock_Config(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();

	// Enable HSE
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = GPIO_PIN_1;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

	// Setup clocks
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_LSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	HAL_StatusTypeDef err = HAL_RCC_OscConfig(&RCC_OscInitStruct);
	if (err != HAL_OK)
	{
		Error_Handler();
	}

	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_DIRECT_HSE;
	RCC_ClkInitStruct.SYSCLKDivider = RCC_DIRECT_HSE_DIV1;

	err = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_WAIT_STATES_1);
	if (err != HAL_OK)
	{
		Error_Handler();
	}
}

static void SystemClockHSI_Config(void)
{
	//RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	//RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	///** Configure the SYSCLKSource clocks dividers */
	//RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
	//RCC_ClkInitStruct.SYSCLKDivider = RCC_RC64MPLL_DIV4;
	//if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_WAIT_STATES_1) != HAL_OK)
	//{
	//	Error_Handler();
	//}

	//RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	//RCC_OscInitStruct.HSEState = RCC_HSE_OFF;
	//if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	//{
	//	Error_Handler();
	//}

	// HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
}

static void PeriphCommonClock_Config(void)
{
	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = { 0 };

	PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SMPS;
	PeriphClkInitStruct.SmpsDivSelection = RCC_SMPSCLK_DIV4;
	PeriphClkInitStruct.KRMRateMultiplier = 4;

	if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
	{
		Error_Handler();
	}
}

static void USART1_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_USART1_CLK_ENABLE();

	GPIO_InitTypeDef GPIO_Init;
	GPIO_Init.Pin = GPIO_PIN_1;
	GPIO_Init.Mode = GPIO_MODE_AF_PP;
	GPIO_Init.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_Init.Pull = GPIO_PULLUP;
	GPIO_Init.Alternate = GPIO_AF1_USART1;
	HAL_GPIO_Init(GPIOA, &GPIO_Init);
	if (LL_PWR_IsEnabledPUPDCfg() != 0)
	{
		LL_PWR_EnableGPIOPullUp(LL_PWR_GPIO_A, GPIO_Init.Pin);
	}
	GPIO_Init.Pin = GPIO_PIN_15;
	GPIO_Init.Alternate = GPIO_AF1_USART1;
	HAL_GPIO_Init(GPIOA, &GPIO_Init);

	huart1.Instance = USART1;
	huart1.Init.BaudRate = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.OverSampling = UART_OVERSAMPLING_8;
	huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart1) != HAL_OK)
	{
		Error_Handler();
	}
}

static void RTC_Init(void)
{
	__HAL_RCC_RTC_CLK_ENABLE();

	__HAL_RCC_CLEAR_IT(RCC_IT_RTCRSTRELRDY);
	/* Force RTC peripheral reset */
	__HAL_RCC_RTC_FORCE_RESET();
	__HAL_RCC_RTC_RELEASE_RESET();
	/* Check if RTC Reset Release flag interrupt occurred or not */
	while (__HAL_RCC_GET_IT(RCC_IT_RTCRSTRELRDY) == 0)
	{
	}
	__HAL_RCC_CLEAR_IT(RCC_IT_RTCRSTRELRDY);

	hrtc.Instance = RTC;
	hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
	hrtc.Init.AsynchPrediv = RTC_ASYNCH_PREDIV;
	hrtc.Init.SynchPrediv = RTC_SYNCH_PREDIV;
	hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
	hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
	hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
	HAL_StatusTypeDef res;
	if ((res = HAL_RTC_Init(&hrtc)) != HAL_OK)
	{
		Error_Handler();
	}
}

static void RNG_Init(void)
{
	hrng.Instance = RNG;
	hrng.Init.ClockErrorDetection = RNG_CED_ENABLE;
	if (HAL_RNG_Init(&hrng) != HAL_OK)
	{
		Error_Handler();
	}
}

static void TIM_Init(void)
{
	TIM_ClockConfigTypeDef sClockSourceConfig = { 0 };
	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	htim2.Instance = TIM2;
	htim2.Init.Prescaler = (SystemCoreClock / 1000) - 1;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 100 - 1;
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
	{
		Error_Handler();
	}
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
	{
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
	{
		Error_Handler();
	}
}

static void TIM_Start(void)
{
	if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
	{
		Error_Handler();
	}
}

static void TIM_Stop(void)
{
	if (HAL_TIM_Base_Stop_IT(&htim2) != HAL_OK)
	{
		Error_Handler();
	}
}

static void LPAWUR_Init(void)
{
	LPAWUR_RadioInitStruct.EnergyDetectorIcal = ED_ICAL_VBAT_3_25_TO_3_50;
	LPAWUR_RadioInitStruct.ClockDivider = 7;
	LPAWUR_RadioInitStruct.EnergyDetectorSwitch = DISABLE;
	LPAWUR_RadioInitStruct.AgcResetMode = AGC_RESET_MODE_NEVER;
	LPAWUR_RadioInitStruct.AgcHoldMode = AGC_HOLD_AFTER_PREAMBLE;
	LPAWUR_RadioInitStruct.AgcMode = AGC_MODE_OFF;
	LPAWUR_RadioInitStruct.AgcHiLvl = AGC_VBAT_0800;
	LPAWUR_RadioInitStruct.DCCurrentSubtraction = ENABLE;
	LPAWUR_RadioInitStruct.AgcLoLvl = AGC_LOW_0;
	HAL_LPAWUR_RFConfigInit(&LPAWUR_RadioInitStruct);

	LPAWUR_FrameInitStruct.TRecAlgoSel = TWO_STEPS;
	LPAWUR_FrameInitStruct.SlowClkCyclePerBitCnt = 16;
	LPAWUR_FrameInitStruct.PayloadLength = 7;
	LPAWUR_FrameInitStruct.SyncThr = 16;
	LPAWUR_FrameInitStruct.SyncLength = 0;
	LPAWUR_FrameInitStruct.PreambleThrCnt = 0x3C;
	LPAWUR_FrameInitStruct.PreambleEnable = ENABLE;
	LPAWUR_FrameInitStruct.FrameSyncCntTimeout = 0x60;
	LPAWUR_FrameInitStruct.FrameSyncPattenHigh = 0x00;
	LPAWUR_FrameInitStruct.FrameSyncPatternLow = 38550;
	LPAWUR_FrameInitStruct.KpGain = 6;
	LPAWUR_FrameInitStruct.KiGain = 10;
	HAL_LPAWUR_FrameInit(&LPAWUR_FrameInitStruct);
}

static void MRSUBG_Init(void)
{
	MRSUBG_RadioInitStruct.lFrequencyBase = 868000000;
	MRSUBG_RadioInitStruct.xModulationSelect = MOD_2FSK;
	MRSUBG_RadioInitStruct.lDatarate = 38400;
	MRSUBG_RadioInitStruct.lFreqDev = 20000;
	MRSUBG_RadioInitStruct.lBandwidth = 100000;
	MRSUBG_RadioInitStruct.dsssExp = 0;
	MRSUBG_RadioInitStruct.outputPower = 14;
	MRSUBG_RadioInitStruct.PADrvMode = PA_DRV_TX_HP;
	HAL_MRSubG_Init(&MRSUBG_RadioInitStruct);

	MRSUBG_PacketSettingsStruct.PreambleLength = 16;
	MRSUBG_PacketSettingsStruct.PostambleLength = 0;
	MRSUBG_PacketSettingsStruct.SyncLength = 31;
	MRSUBG_PacketSettingsStruct.SyncWord = 0x88888888;
	MRSUBG_PacketSettingsStruct.FixVarLength = VARIABLE;
	MRSUBG_PacketSettingsStruct.PreambleSequence = PRE_SEQ_0101;
	MRSUBG_PacketSettingsStruct.PostambleSequence = POST_SEQ_0101;
	MRSUBG_PacketSettingsStruct.CrcMode = PKT_CRC_MODE_8BITS;
	MRSUBG_PacketSettingsStruct.Coding = CODING_NONE;
	MRSUBG_PacketSettingsStruct.DataWhitening = ENABLE;
	MRSUBG_PacketSettingsStruct.LengthWidth = BYTE_LEN_1;
	MRSUBG_PacketSettingsStruct.SyncPresent = ENABLE;
	HAL_MRSubG_PacketBasicInit(&MRSUBG_PacketSettingsStruct);
}

static void EnterDeepSleep(uint32_t sleepForS)
{
	//SystemClockHSI_Config();
	HAL_RCC_DeInit();

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);

	HAL_PWREx_EnableInternalWakeUpLine(PWR_WAKEUP_LPAWUR, PWR_WUP_RISIEDG);

	LL_LPAWUR_SetState(DISABLE);

	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_LPAWUR);
	HAL_SuspendTick();

	HAL_LPAWUR_ClearStatus();
	LL_LPAWUR_SetWakeUpLevel(WAKEUP_FRAME_VALID);
	LL_LPAWUR_SetState(ENABLE);

	//__HAL_PWR_CLEAR_FLAG(PWR_FLAG_DEEPSTOPF);
	//__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WUFA_ALL);
	//__HAL_PWR_CLEAR_FLAG(PWR_FLAG_RTC);
	//__HAL_PWR_CLEAR_FLAG(PWR_FLAG_LPAWUR);

	//HAL_PWREx_EnableInternalWakeUpLine(PWR_WAKEUP_RTC, PWR_WUP_RISIEDG);
	
	//HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);

	//uint32_t realWait = (sleepForS > 0 ? (sleepForS - 1) : 0);

	//HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, realWait, RTC_WAKEUPCLOCK_CK_SPRE_16BITS);
	
	// SystemClock_Config_HSI();

	/* Enter the Deepstop mode */
	printf("Z\n");
	sConfigDEEPSTOP.deepStopMode = PWR_DEEPSTOP_WITH_SLOW_CLOCK_ON;
	HAL_PWR_ConfigDEEPSTOP(&sConfigDEEPSTOP);
	HAL_PWR_EnterDEEPSTOPMode();
}

static void MRSUBG_TxPacket(void)
{
	__HAL_MRSUBG_STROBE_CMD(CMD_TX);

	/* Wait for TX done */
	while ((__HAL_MRSUBG_GET_RFSEQ_IRQ_STATUS() & MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_TX_DONE_F) == 0)
	{
		uint32_t status = __HAL_MRSUBG_GET_RFSEQ_IRQ_STATUS();
		printf("%04lx\n", status);
		HAL_Delay(250);
	}

	/* Clear the IRQ flag */
	__HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_TX_DONE_F);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
	evt = 1;
}

int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart1, (uint8_t*)&ch, 1, HAL_MAX_DELAY);

	return ch;
}

int main(void)
{
	HAL_Init();

	SystemClock_Config();

	PeriphCommonClock_Config();

	USART1_Init();
	printf("[INIT]\n");

	printf("RTC\n");
	RTC_Init();

	printf("RNG\n");
	RNG_Init();

	printf("TIM\n");
	TIM_Init();

	printf("RF\n");
	MRSUBG_Init();

	printf("LRF\n");
	LPAWUR_Init();

	uint32_t random;
	HAL_RNG_GenerateRandomNumber(&hrng, &random);

	targetCounter = 1 + (uint32_t)(((uint64_t)random * 10 + (UINT16_MAX / 2)) / UINT16_MAX);
	printf("Cycle %d\n", targetCounter);

	HAL_MRSubG_PktBasicSetPayloadLength(MSG_SIZE);
	__HAL_MRSUBG_SET_TX_MODE(TX_NORMAL);
	__HAL_MRSUBG_SET_DATABUFFER0_POINTER((uint32_t)&radioData);

	printf("Start\n");
	TIM_Start();
	
	while (1)
	{
		if (evt)
		{
			evt = 0;

			counter += 1;

			if (counter >= targetCounter)
			{
				counter = 0;

				HAL_RNG_GenerateRandomNumber(&hrng, &random);
				targetCounter = 1 + (uint32_t)(((uint64_t)random * 10 + (UINT16_MAX / 2)) / UINT16_MAX);
				printf("TX! Next cycle %d\n", targetCounter);

				MRSUBG_TxPacket();

				txCycles += 1;
				if (txCycles >= MAX_TX_CYCLES)
				{
					break;
				}
			}
		}
	}

	TIM_Stop();

	printf("Going to sleep in 1s\n");
	HAL_Delay(1000);

	EnterDeepSleep(10);

	while (1)
	{
	}
}

void Error_Handler(void)
{
	const char data = 'F';
	HAL_UART_Transmit(&huart1, (uint8_t*)&data, 1, HAL_MAX_DELAY);

	while (1)
	{
		const char data = 'F';
		HAL_UART_Transmit(&huart1, (uint8_t*)&data, 1, HAL_MAX_DELAY);
	}
}

#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
