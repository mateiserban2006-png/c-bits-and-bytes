#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void get_items(void *suitcase, int *indices, int num_indices) 
{
	// takes every index and prints it
	for (int i = 0; i < num_indices; i++) {
		// takes a current pointer
		uint8_t *current = (uint8_t *)suitcase;
		// goes through the suitcase until the index
		for (int j = 0; j < indices[i]; j++) {
			// reads the type of the current object
			int type = *(int *)current;
			// skips the type
			current = current + sizeof(int);
			// for any type it skips over its memory 
			if (type == 1)
				current = current + sizeof(char);
			else if (type == 2)
				current = current + sizeof(int);
			else if (type == 3) // skips the length and the string
				current = current + sizeof(int) + *(int *)current;
			else if (type == 4)
				current = current + sizeof(uint8_t);
			else if (type == 5)
				current = current + sizeof(uint16_t);
		}
		// it reached the current index
		// also skips the type
		int type = *(int *)current;
		current = current + sizeof(int);
		// prints based on the type
		if (type == 1) {
			printf("%c\n", *(char *)current);
		} else if (type == 2) {
			printf("%d\n", *(int *)current);
		} else if (type == 3) {
			// first it skips the saved length
			current = current + sizeof(int);
			printf("\"%s\"\n", (char *)current);
		} else if (type == 4) {
			printf("0x%02X\n", *(uint8_t *)current);
		} else if (type == 5) {
			printf("0x%04X\n", *(uint16_t *)current);
		}
	}
}

int main()
{
	int nr_objects; // nr of objects in the suitcase
	scanf("%d", &nr_objects);
	void *suitcase = malloc(10000);
	if (!suitcase)
		return -1;
	// takes a current pointer that walks through the bytes
	uint8_t *current = (uint8_t *)suitcase; 
	// reads every object 
	for (int i = 0; i < nr_objects; i++) {
		int type;
		scanf("%d", &type);
		// in the suitcase it also saves the data type
		// first it saves the type which is always int
		*(int *)current = type;
		current = current + sizeof(int);
		if (type == 1) {
			// casts it so it's of type char
			scanf(" %c", (char *)current);
			current = current + sizeof(char); // moves on to the next
		} else if (type == 2) {
			// casts it so it's of type int 
			scanf("%d", (int *)current);
			current = current + sizeof(int); // moves past what it read
		} else if (type == 3) {
			int length;
			scanf("%d", &length); // reads the length of the string
			// also saves the length of the string
			*(int *)current = length + 1;
			// then skips the length again because it's an int
			current = current + sizeof(int);
			// if there is any character in the string
			if (length > 0) { // reads the string
				// casts it so it's of type string
				scanf("%s", (char *)current);
			} else { // if the string is null
				// saves that \0 in current
				*(char *)current = '\0';
				// reads the rest which is nothing and does nothing with it
				char buffer[5];
				scanf("%s", buffer);
			}
			current = current + length + 1; // moves past the string
		} else if (type == 4) {
			// casts it so it's of type uint8_t
			scanf("%hhx", (uint8_t *)current);
			current = current + sizeof(uint8_t); // moves past what it read
		} else if (type == 5) {
			// casts it so it's of type uint16_t
			scanf("%hx", (uint16_t *)current);
			current = current + sizeof(uint16_t); // moves past what it read
		}
	}
	int num_indices; // nr of indices
	scanf("%d", &num_indices);
	int *indices = malloc(num_indices * sizeof(int)); // the array of indices
	if (!indices) { // checks if the allocation is ok
		free(suitcase);
		return -1;
	}
	for (int i = 0; i < num_indices; i++) // reads the indices
		scanf("%d", &indices[i]);
	get_items(suitcase, indices, num_indices);
	free(indices);
	free(suitcase);
	return 0;
}
