/* lighshow.c
 * 
 * Student name: Owen O'Keefe
 
*/
#define __DELAY_BACKWARD_COMPATIBLE__ 1
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define DELAY1 0.000001
#define DELAY3 0.01

#define PRESCALE_DIV1 8
#define PRESCALE_DIV3 64
#define TOP1 ((int)(0.5 + (F_CPU/PRESCALE_DIV1*DELAY1))) 
#define TOP3 ((int)(0.5 + (F_CPU/PRESCALE_DIV3*DELAY3)))

#define PWM_PERIOD ((long int)500)

volatile long int count = 0;
volatile long int slow_count = 0;


ISR(TIMER1_COMPA_vect) {
	count++;
}


ISR(TIMER3_COMPA_vect) {
	slow_count += 5;
}


void led_state(uint8_t LED, uint8_t state) {
	switch (LED) {
		case 0:
		if (state != 0) {
			PORTL |= 0b10000000; // Turn on LED 0
			} else {
			PORTL &= ~0b10000000; // Turn off LED 0
		}
		break;
		case 1:
		if (state != 0) {
			PORTL |= 0b00100000; // Turn on LED 1
			} else {
			PORTL &= ~0b00100000; // Turn off LED 1
		}
		break;
		case 2:
		if (state != 0) {
			PORTL |= 0b00001000; // Turn on LED 2
			} else {
			PORTL &= ~0b00001000; // Turn off LED 2
		}
		break;
		case 3:
		if (state != 0) {
			PORTL |= 0b00000010; // Turn on LED 3
			} else {
			PORTL &= ~0b00000010; // Turn off LED 3
		}
		break;
		case 4:
		if (state != 0) {
			PORTL |= 0b00010000; // Turn on LED 4
			} else {
			PORTL &= ~0b00010000; // Turn off LED 4
		}
		break;
		case 5:
		if (state != 0) {
			PORTL |= 0b00000100; // Turn on LED 5
			} else {
			PORTL &= ~0b00000100; // Turn off LED 5
		}
		break;
		case 6:
		if (state != 0) {
			PORTL |= 0b00000010; // Turn on LED 6
			} else {
			PORTL &= ~0b00000010; // Turn off LED 6
		}
		break;
		case 7:
		if (state != 0) {
			PORTL |= 0b00000001; // Turn on LED 7
			} else {
			PORTL &= ~0b00000001; // Turn off LED 7
		}
		break;
		default:
		// Invalid LED number, do nothing
		break;
	}
}




void SOS() {
	uint8_t light[] = {
		0x1, 0, 0x1, 0, 0x1, 0,
		0xf, 0, 0xf, 0, 0xf, 0,
		0x1, 0, 0x1, 0, 0x1, 0,
		0x0
	};

	int duration[] = {
		100, 250, 100, 250, 100, 500,
		250, 250, 250, 250, 250, 500,
		100, 250, 100, 250, 100, 250,
		250
	};

	int length = 19;
	for (int i = 0; i < length; i++) {
		// Set the LED states based on the current light pattern
		for (int j = 0; j < 4; j++) {
			if (light[i] & (1 << j)) {
				led_state(j, 1); // Turn on LED j
				} else {
				led_state(j, 0); // Turn off LED j
			}
		}
		_delay_ms(duration[i]); // Wait for the specified duration
	}
	
}



void glow(uint8_t LED, float brightness) {
	long int threshold = (long int)(PWM_PERIOD * brightness);

	while (1) {
		if (count < threshold) {
			led_state(LED, 1);  // Turn the LED on
			} else if (count < PWM_PERIOD) {
			led_state(LED, 0);  // Turn the LED off
			} else {
			count = 0;
		}
	}
}





void pulse_glow(uint8_t LED) {
	long int threshold = 0;
	int increasing = 1; // Boolean flag to indicate if we are increasing or decreasing the brightness

	while (1) {
		if (count < threshold) {
			led_state(LED, 1); // Turn the LED on
			} else if (count < PWM_PERIOD) {
			led_state(LED, 0); // Turn the LED off
			} else {
			count = 0; // Reset count after one period
		}

		// Adjust the threshold value using slow_count
		if (slow_count >= 10) {
			if (increasing) {
				threshold++;
				if (threshold >= PWM_PERIOD) {
					increasing = 0; // Start decreasing once the maximum brightness is reached
				}
				} else {
				threshold--;
				if (threshold <= 0) {
					increasing = 1; // Start increasing once the minimum brightness is reached
				}
			}
			slow_count = 0; // Reset slow_count after adjustment
		}
	}
}



void light_show() {
	uint8_t light[] = {
		0b00001111, 0b00000000, 0b00001111, 0b00000000, 0b00001111, 0b00000000,
		0b00000110, 0b00000000, 0b00001001, 0b00000000, 0b00001111, 0b00000000,
		0b00001111, 0b00000000, 0b00001111, 0b00000000, 0b00001001, 0b00000000,
		0b00000110, 0b00000000, 0b00001000, 0b00001100, 0b00000110, 0b00000011,
		0b00000001, 0b00000011, 0b00000110, 0b00001100, 0b00001000, 0b00001100,
		0b00000110, 0b00000011, 0b00000001, 0b00000011, 0b00000110, 0b00001111,
		0b00000000, 0b00001111, 0b00000000, 0b00000110, 0b00000000, 0b00000110,
		0b00000000
	};

	int duration[] = {
		250, 250, 250, 250, 250, 250,
		100, 100, 100, 100, 250, 250,
		250, 250, 250, 250, 100, 100,
		100, 100, 100, 100, 100, 100,
		100, 100, 100, 100, 100, 100,
		100, 100, 100, 100, 100, 250,
		250, 250, 250, 250, 250, 250,
		250
	};

	int length = 43;

	for (int i = 0; i < length; i++) {
		for (int j = 0; j < 4; j++) {
			led_state(j, (light[i] & (1 << j)) != 0);
		}
		_delay_ms(duration[i]);
	}

	// Ensure all LEDs are turned off at the end of the light show
	for (int j = 0; j < 4; j++) {
		led_state(j, 0);
	}
}


/
int main() {
    /* Turn off global interrupts while setting up timers. */

	cli();

	/* Set up timer 1, i.e., an interrupt every 1 microsecond. */
	OCR1A = TOP1;
	TCCR1A = 0;
	TCCR1B = 0;
	TCCR1B |= (1 << WGM12);
    /* Next two lines provide a prescaler value of 8. */
	TCCR1B |= (1 << CS11);
	TCCR1B |= (1 << CS10);
	TIMSK1 |= (1 << OCIE1A);

	/* Set up timer 3, i.e., an interrupt every 10 milliseconds. */
	OCR3A = TOP3;
	TCCR3A = 0;
	TCCR3B = 0;
	TCCR3B |= (1 << WGM32);
    /* Next line provides a prescaler value of 64. */
	TCCR3B |= (1 << CS31);
	TIMSK3 |= (1 << OCIE3A);


	/* Turn on global interrupts */
	sei();



/*

	led_state(0, 1);
	_delay_ms(1000);
	led_state(2, 1);
	_delay_ms(1000);
	led_state(1, 1);
	_delay_ms(1000);
	led_state(2, 0);
	_delay_ms(1000);
	led_state(0, 0);
	_delay_ms(1000);
	led_state(1, 0);
	_delay_ms(1000);

*/

/*
	SOS();
*/


/*
	glow(2, .01);
*/




/*
	pulse_glow(3);
 
*/

/*

	light_show();
*/

}
