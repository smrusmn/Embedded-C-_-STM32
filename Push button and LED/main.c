#include <stdio.h>
#include <stdint.h>


/*
		led pin (PA5 or PA13)
		push button PC13
		turn on main clock
		turn on clock for gpio
		configure led pin as output pin
		configure speed, type etc for pin
		give data to be sent to o/p pin
*/


typedef struct
	{
		
		uint32_t MODER;     //0x00
		uint32_t OTYPER;    //0x04
		uint32_t SPEEDR;    //0x08
		uint32_t PUPDR;     //0x0C
		volatile uint32_t IDR;       //0x10
		uint32_t ODR;       //0x14
		uint32_t BSRR;      //0x18
		uint32_t LCKR;      //0x1C
		uint32_t AFRL;      //0x20
		uint32_t AFRH;      //0x24

}GPIO_Def;
	



typedef struct 
{
	uint32_t CR;         //0x00
	uint32_t PLLCFGR;    //0x04
	uint32_t CFGR;       //0x08
	uint32_t CIR;        //0x0C
	uint32_t AHB1RSTR;   //0x10
	uint32_t AHB2RSTR;   //0x14
	uint32_t RESERVED[2];//0x18-0x1C
	uint32_t APB1RSTR;   //0x20
	uint32_t APB2RSTR;   //0x24
	uint32_t RESERVED1[1]; 
	uint32_t RESERVED2[1];//0x2C
	uint32_t AHB1ENR;     //0x30
	uint32_t AHB2ENR;     //0x34

	uint32_t RESERVED3[2];////0x3C
	uint32_t APB1ENR;     //0x40
	uint32_t APB2ENR;     ////0x44
	uint32_t RESERVED4[1]; //0x48
	uint32_t RESERVED5[1]; //0x4C
	uint32_t AHB1LPENR;    //0x50
	uint32_t AHB2LPENR;   //0x54
	
	uint32_t RESERVED6[2]; //0x5C
	uint32_t APB1LPENR;    //0x60
	uint32_t APB2LPENR;    //0x64
	uint32_t RESERVED7[1]; //0x68
	uint32_t RESERVED8[1]; //0x6C
	uint32_t BDCR;         //0x70
	
	uint32_t CSR;          //0x74
	uint32_t RESERVED9[1]; //0x78
	uint32_t RESERVED10[1]; //0x7C
	uint32_t SSCGR;         //0x80
	uint32_t PLLI2SCFGR;    //0x84
	uint32_t RESERVED11[1];   //0x88
	
	uint32_t DCKCFGR2;       //0x8C

}RCC_Def;


#define  RCC_Boundary_Address    0x40023800UL
#define  RCC                     ((RCC_Def*) RCC_Boundary_Address)

#define  GPIOA_Boundary_Address    0x40020000UL
#define  GPIOA                    ((GPIO_Def*) GPIOA_Boundary_Address)

#define  GPIOC_Boundary_Address    0x40020800UL
#define  GPIOC                     ((GPIO_Def*) GPIOC_Boundary_Address)



void delay()
{
	for (uint32_t i=0; i<500000; i++);
}


int main()
{
	//MAIN CLOCK AND CLOCK FOR GPIOA AND GPIOC RESPECTIVELY
	RCC->CR |= (1<<0);
	RCC->AHB1ENR |= (1<<0);
	RCC->AHB1ENR |= (1<<2);
	
	
	//GPIOC FOR PUSH BUTTON PC13
	
	//MODER = BY DEFAULT INPUT STATE 00
	//TYPER = BY DEFAULT PUSH PULL 00
	//SPEEDR = BY DEFAULT LOW SPEED 00
	//GPIOC->IDR |= (1<<13)		... Push Button
	
	
	
	
	
	
	
	//GPIOA FOR LED PA5
	GPIOA->MODER |= (1<<10);
	
	//TYPER = BY DEFAULT PUSH PULL 00
	//SPEEDR = BY DEFAULT LOW SPEED 00
	
	
	int state;
	
	while(1)
	{
		state = (GPIOC->IDR & (1<<13)) >>13;
		
		if (state == 0)
		{
			GPIOA->ODR |= (1<<5);
		}
		else
		{
			GPIOA->ODR &= ~(1<<5);
		}	
	}
}