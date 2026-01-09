#include <stdint.h>

/* --- 1. Define the Neighborhoods --- */
#define PERIPHERAL_BASE (0x40000000U)
#define AHB1_BASE       (PERIPHERAL_BASE + 0x00020000U)

/* --- 2. Define the Houses --- */
/* CHANGE: You need GPIOD (0x4002 0C00), not GPIOA */
#define GPIOD_BASE      (AHB1_BASE + 0x0C00U) 
#define RCC_BASE        (AHB1_BASE + 0x3800U)

/* --- 3. Define the RCC Switches --- */
#define RCC_AHB1ENR_OFFSET (0x30U)
#define RCC_AHB1ENR        ((volatile uint32_t*) (RCC_BASE + RCC_AHB1ENR_OFFSET))

/* CHANGE: Bit 3 enables GPIOD (Bit 0 was GPIOA) */
/* See RM0090 RCC_AHB1ENR register map */
#define RCC_GPIOD_ENABLE_BIT (3U) 

/* --- 4. Define the GPIO Switches --- */
#define GPIO_MODER_OFFSET  (0x00U)
#define GPIOD_MODER        ((volatile uint32_t*) (GPIOD_BASE + GPIO_MODER_OFFSET))

#define GPIO_ODR_OFFSET    (0x14U)
#define GPIOD_ODR          ((volatile uint32_t*) (GPIOD_BASE + GPIO_ODR_OFFSET))

/* CHANGE: We are using Pin 12 */
#define LED_PIN            (12U) 

int main(void)
{
  /* 1. Turn on the Clock for GPIOD (Bit 3) */
  *RCC_AHB1ENR |= (1 << RCC_GPIOD_ENABLE_BIT);

  /* Dummy read to allow voltage to settle (Good practice!) */
  volatile uint32_t dummy;
  dummy = *(RCC_AHB1ENR);
  dummy = *(RCC_AHB1ENR);

  /* 2. Set Pin 12 to Output Mode */
  /* MATH: Pin 12 uses Bits 24 and 25. 
   * We want '01' (Output). 
   * So we set Bit 24 to 1. 
   */
  *GPIOD_MODER |= (1 << (LED_PIN * 2)); 

  /* 3. The Infinite Loop */
  while(1)
  {
    /* Toggle Pin 12 */
    *GPIOD_ODR ^= (1 << LED_PIN);

    /* Rough Delay */
    for (uint32_t i = 0; i < 1000000; i++);
  }
}
