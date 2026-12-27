#include "simonSaysMain.h"

/* Configure an individual GPIO pin. */
void GPIO_SetMode(GPIO_Registers *port, uint8_t pin, uint32_t mode)
{
    volatile uint32_t *config_reg;
    uint32_t shift;

    /* Select CRL for pins 0-7, or CRH for pins 8-15. */
    if (pin < 8U)
    {
        config_reg = &port->CRL;
    }
    else
    {
        config_reg = &port->CRH;
    }

    /* Calculate the position of the pin's four configuration bits. */
    shift = (pin % 8U) * 4U;

    /* Clear the existing four configuration bits. */
    *config_reg &= ~(0xFU << shift);

    /* Apply the new configuration. */
    *config_reg |= (mode << shift);
}


/* Initialize all buttons and LEDs. */
void GPIO_Init(void)
{
    /* Enable AFIO, GPIOA and GPIOB clocks. */
    rcc->APB2ENR |= 0x0000000DU;

    /*
       Disable JTAG but keep SWD enabled.
       This frees PB4 for use as a GPIO button input.
    */
    AFIO_MAPR &= ~(0x7U << 24);
    AFIO_MAPR |=  (0x2U << 24);

    /* Configure LED pins as push-pull outputs. */
    GPIO_SetMode(gpioA, 4U, OUTPUT_PP_2MHZ);  // D0
    GPIO_SetMode(gpioA, 1U, OUTPUT_PP_2MHZ);  // D1
    GPIO_SetMode(gpioA, 0U, OUTPUT_PP_2MHZ);  // D2
    GPIO_SetMode(gpioB, 0U, OUTPUT_PP_2MHZ);  // D3

    /* Configure button pins as floating inputs. */
    GPIO_SetMode(gpioB, 4U, INPUT_FLOATING);  // SW0
    GPIO_SetMode(gpioB, 6U, INPUT_FLOATING);  // SW1
    GPIO_SetMode(gpioB, 8U, INPUT_FLOATING);  // SW2
    GPIO_SetMode(gpioB, 9U, INPUT_FLOATING);  // SW3
}


/* Return 1 if the button is pressed, otherwise return 0. */
int Button_IsPressed(uint8_t pin)
{
    if ((gpioB->IDR & (1U << pin)) == 0U)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/* Turn a selected LED on. */
void LED_On(GPIO_Registers *port, uint8_t pin)
{
    port->ODR |= (1U << pin);
}


/* Turn a selected LED off. */
void LED_Off(GPIO_Registers *port, uint8_t pin)
{
    port->ODR &= ~(1U << pin);
}

/*turns certain LEDs on, delays, then turns off*/
void LED_blink(GPIO_Registers *port, uint8_t pin){
	LED_On(port, pin);
	delay(DELAY_TIME );
	LED_Off(port, pin);
}


void displaySequenceNumber(int number)
{
    // Turn on the LED corresponding to the number
    switch (number)
    {
        case 0:
            LED_On(gpioA, 4U);
            break;

        case 1:
            LED_On(gpioA, 1U);
            break;

        case 2:
            LED_On(gpioA, 0U);
            break;

        case 3:
            LED_On(gpioB, 0U);
            break;
    }

    // Keep the LED on briefly
    delay(DELAY_TIME);

    // Turn off all four LEDs
    LED_Off(gpioA, 4U);
    LED_Off(gpioA, 1U);
    LED_Off(gpioA, 0U);
    LED_Off(gpioB, 0U);

    // Short pause before the next LED
    delay(DELAY_TIME);
}

int getPlayerInput(void)
{
    // Give the player three seconds to respond.
    for (int time = 0; time < 9; time++)
    {
        // Check SW0.
        if (Button_IsPressed(4U))
        {
            delay(20000U);

            if (Button_IsPressed(4U))
            {
                waitForButtonRelease();
                return 0;
            }
        }

        // Check SW1.
        if (Button_IsPressed(6U))
        {
            delay(20000U);

            if (Button_IsPressed(6U))
            {
                waitForButtonRelease();
                return 1;
            }
        }

        // Check SW2.
        if (Button_IsPressed(8U))
        {
            delay(20000U);

            if (Button_IsPressed(8U))
            {
                waitForButtonRelease();
                return 2;
            }
        }

        // Check SW3.
        if (Button_IsPressed(9U))
        {
            delay(20000U);

            if (Button_IsPressed(9U))
            {
                waitForButtonRelease();
                return 3;
            }
        }

        // Wait for one timing interval before checking again.
        delay(DELAY_TIME);
    }

    // Player did not respond within the allowed time.
    return -1;
}

void playGame(void)
{
    int sequence[10];
    int level;
    int playerInput;
    int correct;

    // Generate 10 random numbers and store them.
    for (int i = 0; i < 10; i++)
    {
        sequence[i] = randomNumberTo4();
    }

    // Progress through the 10 levels.
    for (level = 1; level <= 10; level++)
    {
        // Display the sequence for the current level.
        for (int i = 0; i < level; i++)
        {
            displaySequenceNumber(sequence[i]);
        }

        correct = 1;

        // Get the player's responses.
        for (int i = 0; i < level; i++)
        {
            playerInput = getPlayerInput();

            if (playerInput == -1 || playerInput != sequence[i])
            {
                correct = 0;
                break;
            }
        }

        // If the player makes a mistake, end the game.
        if (correct == 0)
        {
            failureSequence(level - 1);
            return;
        }
    }

    // If all 10 levels are completed, the player wins.
    victorySequence(10);
}

/* Wait until all four buttons have been released. */
void waitForButtonRelease(void)
{
    while (Button_IsPressed(4U) || Button_IsPressed(6U) || Button_IsPressed(8U) || Button_IsPressed(9U))
    {
        // Keep waiting while any button is pressed.
    }
}


/*Displays the knightRider sequence(light moving back and forth across all LEDs) 
when the before the game starts until the user presses any button*/
void knightRider(void){
	unsigned int seed = 0;
	while (!Button_IsPressed(4U) && !Button_IsPressed(6U) && !Button_IsPressed(8U) && !Button_IsPressed(9U)){
		LED_blink(gpioA, 0U);
		LED_blink(gpioA, 1U);
		LED_blink(gpioA, 4U);
		LED_blink(gpioB, 0U);
		LED_blink(gpioA, 4U);
		LED_blink(gpioA, 1U);
		LED_blink(gpioA, 0U);
		
		seed++;
}
	srand(seed);
}

/*returns either 0,1,2,3*/
int randomNumberTo4(void)
{
    unsigned int limit;
    unsigned int r;

    limit = RAND_MAX - (RAND_MAX % NUMBER_OF_LEDS);

    while ((r = (unsigned int)rand()) >= limit);

    return r % NUMBER_OF_LEDS;
}

/* Delay function that would help with LED_On and LED_Off*/
void delay(uint32_t count){
	 volatile uint32_t remaining = count;

    while (remaining > 0U)
    {
        remaining--;
    }
}
	

/* Display failure sequence*/
void failureSequence(int level){
	//for loop that displays failure sequence(turning on both red LEDs) four times
	for(int i=0; i<4; i++){
		//turn on both red LEDs and wait for two seconds
		LED_On(gpioA, 1U);
		LED_On(gpioB, 0U);
		delay(DELAY_TIME );
		
		//turn off both red LEDs and wait
		LED_Off(gpioA, 1U);
		LED_Off(gpioB, 0U);
		delay(DELAY_TIME );
	}
	displayLevel(level);
}

/* Display victory sequence*/
void victorySequence(int level){
	//for loop that displays victory sequence(turning on all LEDs) four times
	for(int i=0; i<4; i++){
		LED_On(gpioA, 0U);
		LED_On(gpioA, 1U);
		LED_On(gpioA, 4U);
		LED_On(gpioB, 0U);
		delay(DELAY_TIME );
		
		LED_Off(gpioA, 0U);
		LED_Off(gpioA, 1U);
		LED_Off(gpioA, 4U);
		LED_Off(gpioB, 0U);
		delay(DELAY_TIME );
	}
	displayLevel(level);
}

void displayLevel(int level)
{
    // Display the level in 4-bit binary.

    if (level & 0x01)
        LED_On(gpioB, 0U);
    else
        LED_Off(gpioB, 0U);

    if (level & 0x02)
        LED_On(gpioA, 4U);
    else
        LED_Off(gpioA, 4U);

    if (level & 0x04)
        LED_On(gpioA, 1U);
    else
        LED_Off(gpioA, 1U);

    if (level & 0x08)
        LED_On(gpioA, 0U);
    else
        LED_Off(gpioA, 0U);

    // Keep the binary level displayed briefly.
    delay(DELAY_TIME * 2U);

    // Turn off all LEDs.
    LED_Off(gpioA, 4U);
    LED_Off(gpioA, 1U);
    LED_Off(gpioA, 0U);
    LED_Off(gpioB, 0U);
}


int main(){
	/*Configure the GPIO pins*/
		GPIO_Init();
	
	while(1){
	
		/*Display Knight rider sequence*/
		knightRider();
	
		// Wait until the starting button has been released.
		waitForButtonRelease();
	
		playGame();
		
		// Wait for any button to be pressed to restart.
    while (!Button_IsPressed(4U) && !Button_IsPressed(6U) && !Button_IsPressed(8U) && !Button_IsPressed(9U))
        {
            // Keep waiting.
        }

     // Wait for the restart button to be released.
     waitForButtonRelease();
	}
}
