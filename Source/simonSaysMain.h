
#ifndef MAIN_H
#define MAIN_H

#include <stdint.h>
#include <stdlib.h>

/* GPIO register structure */
typedef struct
{
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_Registers;


/* RCC register structure */
typedef struct
{
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
} RCC_Registers;


/* Peripheral addresses */
#define GPIOA_BASE_ADDRESS  0x40010800U
#define GPIOB_BASE_ADDRESS  0x40010C00U
#define RCC_BASE_ADDRESS    0x40021000U

/* Peripheral pointers */
#define gpioA ((GPIO_Registers *)GPIOA_BASE_ADDRESS)
#define gpioB ((GPIO_Registers *)GPIOB_BASE_ADDRESS)
#define rcc   ((RCC_Registers *)RCC_BASE_ADDRESS)

/* AFIO configuration register */
#define AFIO_MAPR (*(volatile uint32_t *)0x40010004U)

/* GPIO configuration values */
#define OUTPUT_PP_2MHZ  0x2U
#define INPUT_FLOATING  0x4U
#define DELAY_TIME      1000000U
#define NUMBER_OF_LEDS  4U


/* Function declarations */

/*GPIO functions*/
void GPIO_Init(void);
void GPIO_SetMode(GPIO_Registers *port, uint8_t pin, uint32_t mode);
int Button_IsPressed(uint8_t pin);

/*LED functions*/
void LED_On(GPIO_Registers *port, uint8_t pin);
void LED_Off(GPIO_Registers *port, uint8_t pin);
void LED_blink(GPIO_Registers *port, uint8_t pin); //done

/*Game functions*/
void displaySequenceNumber(int number); //done
int getPlayerInput(void); //done
void playGame(void); //done
void waitForButtonRelease(void); //done
void knightRider(void); //done

int randomNumberTo4(void); //done

/*Other functions*/
void delay(uint32_t count); //done
void failureSequence(int level); //done
void victorySequence(int level); //done
void displayLevel(int level);  


#endif
