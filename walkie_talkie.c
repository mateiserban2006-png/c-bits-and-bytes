#include <stdio.h>
#include <stdint.h>

uint16_t encrypt_message(uint8_t msg, uint8_t key) 
{
	// does xor between the message and the key
	uint8_t xored = msg ^ key;
	uint8_t reversed = 0;
	int i;
	// reverses the xor result
	for (i = 0; i < 8; i++) {
		// checks if the current bit is 1
		if (xored & (1 << i))
			reversed |= 1 << (7 - i); // adds it on the opposite side
	}
	// the current bit from reversed and from the key
	uint8_t bit_reversed, bit_key, new_bit;
	uint16_t result = 0;
	for (i = 0; i < 8; i++) {
		// extracts one bit from reversed and from the key
		bit_reversed = (reversed >> i) & 1;
		bit_key = (key >> i) & 1;
		// if the bits are equal
		if (bit_reversed == bit_key)
			new_bit = 1; // the bit it adds is 1
		else
			new_bit = 0; // if not, then 0
		// the bits are numbered from 0 to 15
		// from left to right, first it adds the bit from reversed
		// then adds the newly created bit
		result |= ((uint16_t)bit_reversed << (2 * i + 1));
		result |= ((uint16_t)new_bit << (2 * i));
	}
	// moves the bytes between them, like a swap
	result = (result >> 8) | (result << 8);
	return result; 
}

int main()
{
	// reads the message and the key
	uint8_t msg, key;
	scanf("%hhx %hhx", &msg, &key);
	// prints the solution
	printf("0x%X\n", encrypt_message(msg, key));
	return 0;
}
