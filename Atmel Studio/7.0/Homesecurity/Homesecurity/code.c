#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	// Switches (inputs)
	DDRD &= ~((1 << PD2) | (1 << PD3));
	PORTD |= (1 << PD2) | (1 << PD3); // internal pull-ups

	// Outputs
	DDRB |= (1 << PB0) | (1 << PB1);  // PB0 = LED, PB1 = Speaker

	while (1)
	{
		if (!(PIND & (1 << PD2)) || !(PIND & (1 << PD3)))
		{
			// LED ON
			PORTB |= (1 << PB0);

			// Speaker beep
			PORTB |= (1 << PB1);
			_delay_ms(1);
			PORTB &= ~(1 << PB1);
			_delay_ms(1);
		}
		else
		{
			// LED OFF
			PORTB &= ~(1 << PB0);
			PORTB &= ~(1 << PB1);
		}
	}
}
