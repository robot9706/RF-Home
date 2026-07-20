#include "main.h"

UART_HandleTypeDef huart1;
PWR_DEEPSTOPTypeDef sConfigDEEPSTOP;

SMRSubGConfig_t MRSUBG_RadioInitStruct;
MRSubG_PcktBasicFields_t MRSUBG_PacketSettingsStruct;

static uint32_t wakeupCounter = 0;

#define RF_BUFFER_SIZE 64
__attribute__((aligned(4))) static uint8_t transmitBuffer[RF_BUFFER_SIZE];

#define TX_TIMEOUT_MS 500

static void SystemClock_Config(void)
{
	__HAL_RCC_GPIOB_CLK_ENABLE();

	// Enable HSE on PB1
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = GPIO_PIN_1;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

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

	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_RC64MPLL;
	RCC_ClkInitStruct.SYSCLKDivider = RCC_DIRECT_HSE_DIV1;

	err = HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_WAIT_STATES_1);
	if (err != HAL_OK)
	{
		Error_Handler();
	}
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

static void MRSUBG_Init_Wakeup(void)
{
	MRSUBG_RadioInitStruct.lFrequencyBase = 868000000;
	MRSUBG_RadioInitStruct.xModulationSelect = MOD_OOK;
	MRSUBG_RadioInitStruct.lDatarate = 2000;
	MRSUBG_RadioInitStruct.lFreqDev = 20000;
	MRSUBG_RadioInitStruct.lBandwidth = 50000;
	MRSUBG_RadioInitStruct.dsssExp = 0;
	MRSUBG_RadioInitStruct.outputPower = 14;
	MRSUBG_RadioInitStruct.PADrvMode = PA_DRV_TX_HP;
	HAL_MRSubG_Init(&MRSUBG_RadioInitStruct);

	MRSUBG_PacketSettingsStruct.PreambleLength = 0;
	MRSUBG_PacketSettingsStruct.PostambleLength = 0;
	MRSUBG_PacketSettingsStruct.SyncLength = 0;
	MRSUBG_PacketSettingsStruct.SyncWord = 0x88888888;
	MRSUBG_PacketSettingsStruct.FixVarLength = FIXED;
	MRSUBG_PacketSettingsStruct.PreambleSequence = PRE_SEQ_0101;
	MRSUBG_PacketSettingsStruct.PostambleSequence = POST_SEQ_0101;
	MRSUBG_PacketSettingsStruct.CrcMode = PKT_NO_CRC;
	MRSUBG_PacketSettingsStruct.Coding = CODING_MANCHESTER;
	MRSUBG_PacketSettingsStruct.DataWhitening = DISABLE;
	MRSUBG_PacketSettingsStruct.LengthWidth = BYTE_LEN_1;
	MRSUBG_PacketSettingsStruct.SyncPresent = DISABLE;
	HAL_MRSubG_PacketBasicInit(&MRSUBG_PacketSettingsStruct);

	LL_MRSubG_PacketHandlerManchesterType(MANCHESTER_TYPE0);

	__HAL_MRSUBG_SET_TX_MODE(TX_NORMAL);
	__HAL_MRSUBG_SET_DATABUFFER0_POINTER((uint32_t)&transmitBuffer);
}

static void MX_MRSUBG_Normal(void)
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

	LL_MRSubG_PacketHandlerManchesterType(MANCHESTER_TYPE0);

	__HAL_MRSUBG_SET_TX_MODE(TX_NORMAL);
	__HAL_MRSUBG_SET_DATABUFFER0_POINTER((uint32_t)&transmitBuffer);
}

static HAL_StatusTypeDef MRSUBG_TxPacket(void)
{
	__HAL_MRSUBG_STROBE_CMD(CMD_TX);

	uint32_t tickstart = HAL_GetTick();

	/* Wait for TX done */
	while ((__HAL_MRSUBG_GET_RFSEQ_IRQ_STATUS() & MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_TX_DONE_F) == 0)
	{
		if ((HAL_GetTick() - tickstart) > TX_TIMEOUT_MS)
		{
			return HAL_TIMEOUT;
		}
	}

	/* Clear the IRQ flag */
	__HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_TX_DONE_F);

	return HAL_OK;
}

int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart1, (uint8_t*)&ch, 1, HAL_MAX_DELAY);

	return ch;
}

static void SetupLPAWURFrame(void)
{
	/* bit sync */
	for (int i = 0; i < 5; i++)
		transmitBuffer[i] = 0x00;

	/* Frame sync */
	transmitBuffer[5] = 0x99;

	wakeupCounter += 1;

	/* Payload */
	transmitBuffer[6] = 0x07;
	transmitBuffer[7] = 0x06;
	transmitBuffer[8] = 0x05;
	transmitBuffer[9] = (uint8_t)((wakeupCounter >> 24) & 0xFF);
	transmitBuffer[10] = (uint8_t)((wakeupCounter >> 16) & 0xFF);
	transmitBuffer[11] = (uint8_t)((wakeupCounter >> 8) & 0xFF);
	transmitBuffer[12] = (uint8_t)(wakeupCounter & 0xFF);

	/* CRC */
	EvaluateCrc(&transmitBuffer[6]);

	HAL_MRSubG_PktBasicSetPayloadLength(15);
}

int main(void)
{
	HAL_Init();

	SystemClock_Config();

	PeriphCommonClock_Config();

	USART1_Init();
	printf("[INIT]\n");

	printf("[START]\n");

	while (1)
	{
		printf("Wake\n");
		MRSUBG_Init_Wakeup();
		SetupLPAWURFrame();
		MRSUBG_TxPacket();

		MX_MRSUBG_Normal();
		HAL_MRSubG_PktBasicSetPayloadLength(RF_BUFFER_SIZE);
		__HAL_MRSUBG_STROBE_CMD(CMD_RX);
		
		uint32_t tickStart = HAL_GetTick();

		while (HAL_GetTick() - tickStart < 20000)
		{
			uint32_t irq = __HAL_MRSUBG_GET_RFSEQ_IRQ_STATUS();

			if (irq & MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_OK_F) 
			{
				__HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_OK_F);

				uint32_t actualRec = __HAL_MRSUBG_GET_DATABUFFER_COUNT();

				printf("RX %ld - [ ", actualRec);
				for (uint8_t i = 0; i < actualRec; i++)
					printf("%d ", transmitBuffer[i]);
				printf("] [");

				for (uint8_t i = 0; i < actualRec; i++)
					printf("%c", transmitBuffer[i]);

				printf("]\n");

				__HAL_MRSUBG_STROBE_CMD(CMD_RX);
			}
			else if (irq & MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_CRC_ERROR_F) 
			{
				printf("CRC Error\n\r");

				__HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_CRC_ERROR_F);
				__HAL_MRSUBG_STROBE_CMD(CMD_RX);
			}
			else if (irq & MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_TIMEOUT_F)
			{
				printf("RX Timeout\n\r");

				__HAL_MRSUBG_CLEAR_RFSEQ_IRQ_FLAG(MR_SUBG_GLOB_STATUS_RFSEQ_IRQ_STATUS_RX_TIMEOUT_F);
				__HAL_MRSUBG_STROBE_CMD(CMD_RX);
			}
		}

		__HAL_MRSUBG_STROBE_CMD(CMD_SABORT);
	}
}

void Error_Handler(void)
{
	const char data = 'F';
	HAL_UART_Transmit(&huart1, (uint8_t*)&data, 1, HAL_MAX_DELAY);

	while (1)
	{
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
