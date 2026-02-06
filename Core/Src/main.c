#include "main.h"
#include "stm32f446xx.h"
#include "core_cm4.h"
#include <stdint.h>


void SystemClock_Config(void);

static void LED_init(void) {
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  (void)RCC->AHB1ENR;
  GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;
  GPIOA->MODER |= GPIO_MODER_MODE5_0;
}

static void SysTick_init(void) {
  // start from N - 1
  const uint32_t N = 84000; // 84MHz
  SysTick->LOAD = N - 1U;
  // reset counter
  SysTick->VAL = 0U;
  // Get MHz from cpu, enable interrupt, start countdown
  SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | 
                   SysTick_CTRL_TICKINT_Msk | 
                   SysTick_CTRL_CLKSOURCE_Msk;
    }

volatile uint32_t sys_tick_counter = 0; // ms counter

void SysTick_Handler(void) {
  sys_tick_counter++;
}

void delay_ms(uint32_t ms) {
  uint32_t start_ms = sys_tick_counter;
  while((sys_tick_counter - start_ms) < ms);
}


int main(void) {
  SystemClock_Config();
  SysTick_init();
  LED_init();

  while (1) {
    GPIOA->ODR ^= GPIO_ODR_OD5;
    delay_ms(500);
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void) {
    GPIOA->ODR ^= GPIO_ODR_OD5;
    while (1) {
    }
}