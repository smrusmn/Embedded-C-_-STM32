#include <stdio.h>
#include <stdint.h>

// Blinking LED as per CMSIS Method

//           STEPS:
// create a structure for GPIO
// create a structure for RCC
// Use pointers to turn the specific bit on/off in registers in structures


typedef struct
	{
		
		uint32_t MODER;
		uint32_t OTYPER;
		uint32_t SPEEDR;
		uint32_t PUPDR;
		uint32_t IDR;
		uint32_t ODR;
		uint32_t BSRR;
		uint32_t LCKR;
		uint32_t AFRL;
		uint32_t AFRH;

}GPIO_Def;
	



typedef struct 
{
	uint32_t CR;
	uint32_t PLLCFGR;
	uint32_t CFGR;
	uint32_t CIR;
	uint32_t AHB1RSTR;
	uint32_t AHB2RSTR;
	uint32_t AHB3RSTR;
	uint32_t RESERVED[1];
	uint32_t APB1RSTR;
	uint32_t APB2RSTR;
	uint32_t RESERVED1[1];
	uint32_t RESERVED2[1];
	uint32_t AHB1ENR;
	uint32_t AHB2ENR;
	uint32_t AHB3ENR;
	uint32_t RESERVED3[1];
	uint32_t APB1ENR;
	uint32_t APB2ENR;
	uint32_t RESERVED4[1];
	uint32_t RESERVED5[1];
	uint32_t AHB1LPENR;
	uint32_t AHB2LPENR;
	uint32_t AHB3LPENR;
	uint32_t RESERVED6[1];
	uint32_t APB1LPENR;
	uint32_t APB2LPENR;
	uint32_t RESERVED7[1];
	uint32_t RESERVED8[1];
	uint32_t BDCR;
	uint32_t CSR;
	uint32_t RESERVED9[1];
	uint32_t RESERVED10[1];
	uint32_t SSCGR;
	uint32_t PLLI2SCFGR;
	uint32_t PLLSAICFGR;
	uint32_t DCKCFGR;
	uint32_t CKGATENR;
	uint32_t DCKCFGR2;

}RCC_Def;
	

#define GPIOA_BASE_ADDR  0x40020000
#define GPIOA ((GPIO_Def*) GPIOA_BASE_ADDR)

#define RCC_BASE_ADDR  0x40023800
#define RCC ((RCC_Def*) RCC_BASE_ADDR)



void delay()
{
	for (uint32_t i=0; i<500000; i++);
}

int main()
{
	RCC->CR |= (1<<0);
	RCC->AHB1ENR |= (1<<0);
	
	GPIOA->MODER &= ~(3U<<10);
	GPIOA->MODER |= (1U<<10);
	
	
	while (1)
	{
		GPIOA->ODR |= (1<<5);
		delay(); delay();
		GPIOA->ODR &= ~(1<<5);
		delay(); delay();
	
	}
};
