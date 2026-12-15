#include "stm32f1xx_hal.h"
#include "string.h"

volatile uint32_t ms;
void SysTick_Handler() {ms++;}
uint32_t LYJ_GetTick(void) {return ms;}

/*
 * ========== ========== ========== ========== ==========
 *                       LED ITEMS
 * ========== ========== ========== ========== ==========
 */
typedef enum {
	LYJ_LED_OFF,
	LYJ_LED_ON,
} LYJ_LED_Mode_TypeDef;



/*
 * ========== ========== ========== ========== ==========
 *                      SENSOR ITEMS
 * ========== ========== ========== ========== ==========
 */
typedef enum {
	LYJ_SENSOR_NOT_TRIGGERED,
	LYJ_SENSOR_TRIGGERED
} LYJ_SensorStatus_TypeDef;

typedef enum {
	LYJ_SENSOR_TRIGGERED_NOT_VALID,
	LYJ_SENSOR_TRIGGERED_VALID
} LYJ_SensorValidityStatus_TypeDef;

typedef struct {
	GPIO_TypeDef *GPIOx;
	uint16_t GPIO_PIN_x;
	volatile LYJ_SensorStatus_TypeDef			IsTriggered;
	volatile LYJ_SensorValidityStatus_TypeDef	IsTriggeredValid;
	volatile uint32_t 							LastTriggered;
	volatile uint32_t							CountTick;
} LYJ_FC51_TypeDef;

void LYJ_FC51_Sensor_Init(
		LYJ_FC51_TypeDef *outerSensor,
		LYJ_FC51_TypeDef *innerSensor,
		LYJ_FC51_TypeDef *exitSensor
		)
{
	outerSensor->GPIOx 			= GPIOB;
	outerSensor->GPIO_PIN_x 	= GPIO_PIN_12;
	outerSensor->IsTriggered	= LYJ_SENSOR_NOT_TRIGGERED;
	outerSensor->LastTriggered	= 0;

	innerSensor->GPIOx 			= GPIOB;
	innerSensor->GPIO_PIN_x 	= GPIO_PIN_13;
	innerSensor->IsTriggered	= LYJ_SENSOR_NOT_TRIGGERED;
	innerSensor->LastTriggered	= 0;

	exitSensor->GPIOx 			= GPIOB;
	exitSensor->GPIO_PIN_x 		= GPIO_PIN_14;
	exitSensor->IsTriggered		= LYJ_SENSOR_NOT_TRIGGERED;
	exitSensor->LastTriggered	= 0;
}

void LYJ_FC51_Debouncing(
		LYJ_FC51_TypeDef *fc51,
		uint32_t debounceTime
		)
{
	if(fc51->IsTriggered == LYJ_SENSOR_TRIGGERED)
	{
		fc51->CountTick = LYJ_GetTick();

	  if(fc51->CountTick - fc51->LastTriggered >= debounceTime)
	  {
		  fc51->IsTriggered = LYJ_SENSOR_NOT_TRIGGERED;

		  uint32_t idr = fc51->GPIOx->IDR;
		  uint32_t pin = fc51->GPIO_PIN_x;

		  if		((idr & pin) == 0)
			  fc51->IsTriggeredValid	= LYJ_SENSOR_TRIGGERED_VALID;
		  else
			  fc51->IsTriggeredValid	= LYJ_SENSOR_TRIGGERED_NOT_VALID;
	  }
	}
}

LYJ_FC51_TypeDef Sensor_EntryA = {0};
LYJ_FC51_TypeDef Sensor_EntryB = {0};
LYJ_FC51_TypeDef Sensor_Exit = {0};

/*
 * ========== ========== ========== ========== ==========
 *                      SENSOR ITEMS
 * ========== ========== ========== ========== ==========
 */
uint8_t LYJ_7SEGMENT_NUMBER_LIBRARY[11] = {
		0b00111111, //0
		0b00000110, //1
		0b01011011, //2
		0b01001111, //3
		0b01100110, //4
		0b01101101, //5
		0b01111101, //6
		0b00000111, //7
		0b01111111, //8
		0b01101111, //9
		0b00000000, //empty
};
//bit0=A, bit1=B, bit2=C, bit3=D, bit4=E, bit5=F, bit6=G, bit7=DP
const uint8_t LYJ_7SEGMENT_LETTER_LIBRARY[26] = {
    0b01110111, // A
    0b01111100, // b
    0b00111001, // C
    0b01011110, // d
    0b01111001, // E
    0b01110001, // F
    0b01101111, // g
    0b01110110, // H
    0b00000110, // I
    0b00001110, // J
    0b01110101, // K
    0b00111000, // L
    0b00110111, // M
    0b01010100, // n
    0b00111111, // O
    0b01110011, // P
    0b01100111, // q
    0b01010000, // r
    0b01101101, // S
    0b01111000, // t
    0b00111110, // U
    0b00011100, // v
    0b00101010, // W
    0b01110110, // X
    0b01101110, // y
    0b01011011  // Z
};

typedef struct {
	GPIO_TypeDef	*DigitPin_GPIOx[3];
	uint16_t		DigitPin_GPIO_PIN_x[3];
	GPIO_TypeDef	*SegmentPin_GPIOx[8];
	uint16_t		SegmentPin_GPIO_PIN_x[8];
	volatile uint8_t Buffer[3];
	volatile uint8_t ScanIndex;
} LYJ_3D7S_TypeDef;

void LYJ_3D7S_Init(
		LYJ_3D7S_TypeDef *seg
		)
{
	// Ones
	seg->DigitPin_GPIOx[0]		= GPIOA;
	seg->DigitPin_GPIO_PIN_x[0] = GPIO_PIN_1;
	// Tens
	seg->DigitPin_GPIOx[1]		= GPIOA;
	seg->DigitPin_GPIO_PIN_x[1] = GPIO_PIN_2;
	// Hundred
	seg->DigitPin_GPIOx[2]		= GPIOB;
	seg->DigitPin_GPIO_PIN_x[2] = GPIO_PIN_10;

	// Segment A
	seg->SegmentPin_GPIOx[0] 		= GPIOB;
	seg->SegmentPin_GPIO_PIN_x[0]	= GPIO_PIN_1;
	// Segment B
	seg->SegmentPin_GPIOx[1] 		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[1]	= GPIO_PIN_0;
	// Segment C
	seg->SegmentPin_GPIOx[2]		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[2]	= GPIO_PIN_4;
	// Segment D
	seg->SegmentPin_GPIOx[3]		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[3]	= GPIO_PIN_6;
	// Segment E
	seg->SegmentPin_GPIOx[4]		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[4]	= GPIO_PIN_7;
	// Segment F
	seg->SegmentPin_GPIOx[5]		= GPIOB;
	seg->SegmentPin_GPIO_PIN_x[5]	= GPIO_PIN_0;
	// Segment G
	seg->SegmentPin_GPIOx[6]		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[6]	= GPIO_PIN_3;
	// Dot
	seg->SegmentPin_GPIOx[7]		= GPIOA;
	seg->SegmentPin_GPIO_PIN_x[7]	= GPIO_PIN_5;

	seg->Buffer[0] = 0x00;
	seg->Buffer[1] = 0x00;
	seg->Buffer[2] = 0x00;

	seg->ScanIndex = 0;

	GPIOA->BRR = 0xFF;
	GPIOB->BRR = (0x01 << 0) | (0x01 << 1) | (0x01 << 10);
}



void LYJ_3D7S_WriteDigit(
		LYJ_3D7S_TypeDef *seg,
		uint8_t digit
		)
{
	for (uint8_t i = 0; i < 3; i++)
	{
		if (i == digit)
			seg->DigitPin_GPIOx[i]->BRR  = seg->DigitPin_GPIO_PIN_x[i];
		else
			seg->DigitPin_GPIOx[i]->BSRR = seg->DigitPin_GPIO_PIN_x[i];
	}
}

void LYJ_3D7S_WriteSegment(
		LYJ_3D7S_TypeDef *seg,
		uint8_t segmentCode
		)
{
	for (uint8_t i = 0; i < 8; i++)
	{
		if ( (segmentCode >> i) & 0x01 )
			seg->SegmentPin_GPIOx[i]->BSRR = seg->SegmentPin_GPIO_PIN_x[i]; // 置高（点亮该段）
		else
			seg->SegmentPin_GPIOx[i]->BRR  = seg->SegmentPin_GPIO_PIN_x[i]; // 拉低（熄灭该段）
	}
}

void LYJ_3D7S_WriteNumber(
		LYJ_3D7S_TypeDef *seg,
		uint16_t decNumber
		)
{
	if (decNumber > 999)
		decNumber = 999;

	uint8_t hundreds = decNumber / 100;
	uint8_t tens = decNumber / 10 % 10;
	uint8_t ones = decNumber % 10;

	if (hundreds == 0)
		hundreds = 10;

	if (hundreds == 10 && tens == 0)
		tens = 10;

	seg->Buffer[2] = LYJ_7SEGMENT_NUMBER_LIBRARY[hundreds];
	seg->Buffer[1] = LYJ_7SEGMENT_NUMBER_LIBRARY[tens];
	seg->Buffer[0] = LYJ_7SEGMENT_NUMBER_LIBRARY[ones];

}

static uint8_t LYJ_3D7S_CharToCode(
		char ch
		)
{
	if (ch >= 'A' && ch <= 'Z') return LYJ_7SEGMENT_LETTER_LIBRARY[ch - 'A'];
	if (ch >= 'a' && ch <= 'z') return LYJ_7SEGMENT_LETTER_LIBRARY[ch - 'a'];
	if (ch >= '0' && ch <= '9') return LYJ_7SEGMENT_NUMBER_LIBRARY[ch - '0'];
	return 0x00;
}

void LYJ_3D7S_WriteString(
		LYJ_3D7S_TypeDef *seg,
		const char *str
		)
{
	if (str[0] != '\0')
		seg->Buffer[2] = LYJ_3D7S_CharToCode(str[0]);
	else
		seg->Buffer[2] = 0x00;

	if (str[0] != '\0' && str[1] != '\0')
		seg->Buffer[1] = LYJ_3D7S_CharToCode(str[1]);
	else
		seg->Buffer[1] = 0x00;

	if (str[0] != '\0' && str[1] != '\0' && str[2] != '\0')
		seg->Buffer[0] = LYJ_3D7S_CharToCode(str[2]);
	else
		seg->Buffer[0] = 0x00;
}

void LYJ_3D7S_Scan(
		LYJ_3D7S_TypeDef *seg
		)
{
		LYJ_3D7S_WriteDigit(seg, 0xFF);
		LYJ_3D7S_WriteSegment(seg, seg->Buffer[seg->ScanIndex]);
		LYJ_3D7S_WriteDigit(seg, seg->ScanIndex);
		seg->ScanIndex = (seg->ScanIndex + 1) % 3;
}

void LYJ_3D7S_CYCLE(
		LYJ_3D7S_TypeDef *seg,
		const char *str,
		uint32_t time
		)
{
	static uint32_t lastCycle = 0;
	static uint32_t i = 0;

	uint32_t len = strlen(str);
	uint32_t currentTick = LYJ_GetTick();

	if (currentTick - lastCycle >= time)
	{
		char tempBuffer[3];

		for (uint8_t j = 0; j < 3; j++)
		{
			tempBuffer[j] = str[(i + j) % len];
		}

		LYJ_3D7S_WriteString(seg, tempBuffer);

		i = (i + 1) % len;
		lastCycle = currentTick;
	}
}

LYJ_3D7S_TypeDef SegmentDisplay = {0};

int main(void)
{
	/*
	 * ========== ========== ========== ========== ==========
	 *                   RCC INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */

	/*
	 * Clock Enable
	 * 	0	AFIO
	 * 	2	GPIOA
	 * 	3	GPIOB
	 * 	4	GPIOC
	 * 11	TIM1
	 */
	RCC->APB2ENR =
			(1 <<  0) |
			(1 <<  2) |
			(1 <<  3) |
			(1 <<  4) |
			(1 << 11);
	/*
	 * Clock Enable
	 * 2	TIM4
	 */
	RCC->APB1ENR =
			(1 <<  2);

	/*
	 * ========== ========== ========== ========== ==========
	 *                  GPIO INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */

	/*
	 * GPIOA 0,1,2,3,4,5,6,7
	 * PA0	GPO_PP + Output_2MHz
	 * PA1	GPO_PP + Output_2MHz
	 * PA2	GPO_PP + Output_2MHz
	 * PA3	GPO_PP + Output_2MHz
	 * PA4	GPO_PP + Output_2MHz
	 * PA5	GPO_PP + Output_2MHz
	 * PA6	GPO_PP + Output_2MHz
	 * PA7	GPO_PP + Output_2MHz
	 */
	GPIOA->CRL = 0x22222222;
	/*
	 * GPIOB 0,1,5,6
	 * PB0	GPO_PP + Output_2MHz
	 * PB1	GPO_PP + Output_2MHz
	 * PB5	GPO_PP + Output_2MHz
	 * PB6	GPO_PP + Output_2MHz
	 */
	GPIOB->CRL = 0x02200022;
	/*
	 * GPIOB 10,12,13,14
	 * PB10	GPO_PP + Output_2MHz
	 * PB12 WithPull + Input
	 * PB13 WithPull + Input
	 * PB14 WithPull + Input
	 */
	GPIOB->CRH = 0x08880200;
	/*
	 * GPIOC 13
	 * PC13	GPO_PP + Output_2MHz
	 */
	GPIOC->CRH = 0x00200000;
	/*
	 * PULL UP B12,B13,B14
	 */
	GPIOB->BSRR = (1 << 12) | (1 << 13) | (1 << 14);

	/*
	 * ========== ========== ========== ========== ==========
	 *                  AFIO INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */

	/*
	 * AFIO 12,13,14
	 * PB12
	 * PB13
	 * PB14
	 */
	AFIO->EXTICR[3]	= 0x0111;

	/*
	 * ========== ========== ========== ========== ==========
	 *                  EXTI INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */

	/*
	 * EXTI 12,13,14
	 * 12	Falling
	 * 13	Falling
	 * 14	Falling
	 */
	EXTI->FTSR	= 0x7000;
	EXTI->PR	= 0x7000;
	EXTI->IMR	= 0x7000;

	/*
	 * ========== ========== ========== ========== ==========
	 *                  NVIC INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */

	/*
	 * NVIC 12,13,14
	 * 40 EXTI15_10_IRQn
	 */
	NVIC->ISER[EXTI15_10_IRQn/32] = 0x01 << EXTI15_10_IRQn%32;
	NVIC->IP[EXTI15_10_IRQn] = 14;
	/*
	 * TIM 4
	 * 30 TIM4_IRQn
	 */
	NVIC->ISER[TIM4_IRQn/32] = 0x01 << 30;
	NVIC->IP[TIM4_IRQn] = 13;

	/*
	 * ========== ========== ========== ========== ==========
	 *                  TIM4 INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */
	TIM4->CR1	= 0x00;
	TIM4->PSC	= 80-1;
	TIM4->ARR	= 200-1;
	TIM4->EGR	= 0x01;
	TIM4->SR	= 0x00;
	TIM4->DIER	= 0x01;

	TIM4->CR1	= 0x01;

	/*
	 * ========== ========== ========== ========== ==========
	 *                 SYSTICK INITIALIZATION
	 * ========== ========== ========== ========== ==========
	 */
	SysTick->LOAD	= 8000000/1000 - 1;
	SysTick->VAL	= 0;
	SysTick->CTRL	= 0x07;


	/*
	 * ========== ========== ==========
	 *        LED INDICATOR INIT
	 * ========== ========== ==========
	 */
	uint32_t LED_C13_LastToggle = 0;
	uint32_t LED_Green_LastOn = 0;
	LYJ_LED_Mode_TypeDef LED_Green_Mode = LYJ_LED_OFF;
	uint32_t LED_Red_LastOn = 0;
	LYJ_LED_Mode_TypeDef LED_Red_Mode = LYJ_LED_OFF;



	/*
	 * ========== ========== ==========
	 *         GATE SENSOR INIT
	 * ========== ========== ==========
	 */
	LYJ_FC51_Sensor_Init(
			&Sensor_EntryA,
			&Sensor_EntryB,
			&Sensor_Exit
			);

	/*
	 * ========== ========== ==========
	 *      3 DIGIT 7 SEGMENT INIT
	 * ========== ========== ==========
	 */
	LYJ_3D7S_Init(
		  &SegmentDisplay
		  );
	TIM4->CR1 |= 0x01;

	/*
	 * ========== ========== ==========
	 *      3 DIGIT 7 SEGMENT INIT
	 * ========== ========== ==========
	 */
	const  char *groupName = "G01";
	LYJ_3D7S_WriteString(&SegmentDisplay, groupName);

	uint32_t currentTick = LYJ_GetTick();
	while (LYJ_GetTick() - currentTick < 5000) {}

	/*
	 * ========== ========== ==========
	 *         CAR PARK DISPLAY
	 * ========== ========== ==========
	 */
	uint16_t carParkAvailableSlot = 80;
	LYJ_3D7S_WriteNumber(&SegmentDisplay, carParkAvailableSlot);

	while(1)
	{

	  /* ========== ========== ========== ========== ==========
	   *                 INNER SENSOR CHECKING
	   * ========== ========== ========== ========== ==========
	   */
	  LYJ_FC51_Debouncing(
			  &Sensor_EntryB,
			  200
			  );
	  if(Sensor_EntryA.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_NOT_VALID)
		  Sensor_EntryB.IsTriggeredValid = LYJ_SENSOR_TRIGGERED_NOT_VALID;



	  /* ========== ========== ========== ========== ==========
	   *             OUTER SENSOR TIMEOUT CHECKING
	   * ========== ========== ========== ========== ==========
	   */
	  LYJ_FC51_Debouncing(
			  &Sensor_EntryA,
			  200
			  );
	  if	(
			  Sensor_EntryA.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_VALID &&
			  Sensor_EntryB.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_NOT_VALID &&
			  (LYJ_GetTick() - Sensor_EntryA.LastTriggered > 3000)
			  )
	  {
		  Sensor_EntryA.IsTriggeredValid = LYJ_SENSOR_TRIGGERED_NOT_VALID;
	  }



	  /* ========== ========== ========== ========== ==========
	   *            ENTRY SENSOR CONDITION CHECKING
	   * ========== ========== ========== ========== ==========
	   */
	  if	(
			  Sensor_EntryA.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_VALID &&
			  Sensor_EntryB.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_VALID
			  )
	  {
		  Sensor_EntryA.IsTriggeredValid = LYJ_SENSOR_TRIGGERED_NOT_VALID;
		  Sensor_EntryB.IsTriggeredValid = LYJ_SENSOR_TRIGGERED_NOT_VALID;
		  if(Sensor_EntryA.LastTriggered < Sensor_EntryB.LastTriggered)
		  {
			  if(carParkAvailableSlot > 0)
			  {
				  carParkAvailableSlot -= 10;
				  LED_Green_Mode = LYJ_LED_ON;
				  GPIOB->BSRR |= 0x01 << 5;
				  LED_Green_LastOn = LYJ_GetTick();
			  }
		  }
		  if(carParkAvailableSlot > 0)
			  LYJ_3D7S_WriteNumber(
					  &SegmentDisplay,
					  carParkAvailableSlot
					  );
	  }

	  /* ========== ========== ========== ========== ==========
	   *             EXIT SENSOR CONDITION CHECKING
	   * ========== ========== ========== ========== ==========
	   */
	  LYJ_FC51_Debouncing(
			  &Sensor_Exit,
			  500
			  );

	  if(Sensor_Exit.IsTriggeredValid == LYJ_SENSOR_TRIGGERED_VALID)
	  {
		  Sensor_Exit.IsTriggeredValid = LYJ_SENSOR_TRIGGERED_NOT_VALID;
		  if(carParkAvailableSlot < 200)
		  {
			  carParkAvailableSlot += 10;
			  LED_Red_Mode = LYJ_LED_ON;
			  GPIOB->BSRR |= 0x01 << 6;
			  LED_Red_LastOn = LYJ_GetTick();
		  }
		  LYJ_3D7S_WriteNumber(
				  &SegmentDisplay,
				  carParkAvailableSlot
				  );
	  }








	  /* ========== ========== ========== ========== ==========
	   *              ENTRY AND EXIT LED CHECKING
	   * ========== ========== ========== ========== ==========
	   */
		if (
				LED_Green_Mode == LYJ_LED_ON &&
				LYJ_GetTick() - LED_Green_LastOn >= 1000
			)
		{
			LED_Green_Mode = LYJ_LED_OFF;
			GPIOB->BRR = 0x01 << 5;
		}
		if (
				LED_Red_Mode == LYJ_LED_ON &&
				LYJ_GetTick() - LED_Red_LastOn >= 1000
			)
		{
			LED_Red_Mode = LYJ_LED_OFF;
			GPIOB->BRR = 0x01 << 6;
		}



	  /* ========== ========== ========== ========== ==========
	   *              ENTRY AND EXIT LED CHECKING
	   * ========== ========== ========== ========== ==========
	   */
	  if(carParkAvailableSlot <= 0)
	  {
		  char *fullMessage = "FULL  ";
		  LYJ_3D7S_CYCLE(
				  &SegmentDisplay,
				  fullMessage,
				  500
				  );
	  }


		if (LYJ_GetTick() - LED_C13_LastToggle >= 500)
		{
			uint32_t odr13	= GPIOC->ODR >> 13;
			if ( (odr13 & 0x01) == 1)
				GPIOC->BRR = 0x01 << 13;
			else
				GPIOC->BSRR = 0x01 << 13;
			LED_C13_LastToggle = LYJ_GetTick();
		}
	}

	return 0;
}

void TIM4_IRQHandler(void)
{
	uint32_t sr		= TIM4->SR;
	if( (sr & 0x01))
	{
		TIM4->SR = ~0x01;
		LYJ_3D7S_Scan(&SegmentDisplay);
	}
}

void EXTI15_10_IRQHandler(void)
{
	if(EXTI->PR & 0x01 << 12)
	{
		EXTI->PR = 0x01 << 12;
		Sensor_EntryA.IsTriggered	= LYJ_SENSOR_TRIGGERED;
		Sensor_EntryA.LastTriggered	= LYJ_GetTick();
	}
	if(EXTI->PR & 0x01 << 13)
	{
		EXTI->PR = 0x01 << 13;
		Sensor_EntryB.IsTriggered	= LYJ_SENSOR_TRIGGERED;
		Sensor_EntryB.LastTriggered	= LYJ_GetTick();
	}
	if(EXTI->PR & 0x01 << 14)
	{
		EXTI->PR = 0x01 << 14;
		Sensor_Exit.IsTriggered		= LYJ_SENSOR_TRIGGERED;
		Sensor_Exit.LastTriggered	= LYJ_GetTick();
	}
}


