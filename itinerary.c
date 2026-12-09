#include <stdio.h>
#include <stdlib.h>

void solve_itinerary(int rows, int cols, int matrix[rows][cols], int start_x, int start_y, unsigned char *instrs, int num_instrs) 
{	
	int px = start_x, py = start_y; // the start positions
	int first_bit, sum = 0; // the first bit of the number and the sum of bits 2-4
	int *special = calloc(num_instrs, sizeof(int)); // set to 1 if the go back
	if (!special) //								   instruction happened
		return;
	int i = 0;
	while (i < num_instrs) { // goes through all the instructions
		first_bit = (instrs[i] >> 7) & 1; // extracts the first 4 bits
		sum = (instrs[i] >> 4) & 0x7; // the sum of bits 2-4
		int times; // how many times it does an instruction
		int cx = px, cy = py; // the current positions
		int ok;
		if (first_bit == 0) { // if the first bit is 0
			if (sum == 0) // if it's 0b0000
				times = 1;
			else
				times = sum;
			for (int t = 0; t < times; t++)	{ // does the instruction times times
				ok = 1;
				if ((instrs[i] >> 3) & 1) { // if the bit is towards west
					cx--; // checks if there are walls or if it goes out of the maze
					if (cx < 0 || matrix[py][px] & 8 || matrix[cy][cx] & 2)
						ok = 0;
				} else if ((instrs[i] >> 2) & 1) { // if the bit is towards south
					cy++; // checks if there are walls or if it goes out of the maze
					if (cy >= rows || matrix[py][px] & 4 || matrix[cy][cx] & 1)
						ok = 0;
				} else if ((instrs[i] >> 1) & 1) { // if the bit is towards east
					cx++; // checks if there are walls or if it goes out of the maze
					if (cx >= cols || matrix[py][px] & 2 || matrix[cy][cx] & 8)
						ok = 0;
				} else if (instrs[i] & 1) { // if the bit is towards north
					cy--; // checks if there are walls or if it goes out of the maze
					if (cy < 0 || matrix[py][px] & 1 || matrix[cy][cx] & 4)
						ok = 0;
				}
				if (ok) {
					px = cx;
					py = cy;
				}
			}
			i++;
			continue;
		}
		// if the first bit is 1 and the go back instr didn't happen yet
		if (!special[i] && first_bit == 1 && sum > 0) {
			// saves that it did that go back
			special[i] = 1;
			i = i - sum;
			if (i < 0)
				i = 0;
			continue;
		}
		ok = 1;
		if ((instrs[i] >> 3) & 1) { // if the bit is towards west
			cx--; // checks if there are walls or if it goes out of the maze
			if (cx < 0 || matrix[py][px] & 8 || matrix[cy][cx] & 2)
				ok = 0;
		} else if ((instrs[i] >> 2) & 1) { // if the bit is towards south
			cy++; // checks if there are walls or if it goes out of the maze
			if (cy >= rows || matrix[py][px] & 4 || matrix[cy][cx] & 1)
				ok = 0;
		} else if ((instrs[i] >> 1) & 1) { // if the bit is towards east
			cx++; // checks if there are walls or if it goes out of the maze
			if (cx >= cols || matrix[py][px] & 2 || matrix[cy][cx] & 8)
				ok = 0;
		} else if (instrs[i] & 1) { // if the bit is towards north
			cy--; // checks if there are walls or if it goes out of the maze
			if (cy < 0 || matrix[py][px] & 1 || matrix[cy][cx] & 4)
				ok = 0;
		}
		if (ok) {
			px = cx;
			py = cy;
		}
		i++;
	}
	printf("(%d, %d)\n", px, py); // prints the coordinates of the destination
	free(special);
}

int main(void)
{
	// reads the nr of rows and columns
	int rows, cols;
	scanf("%d %d", &rows, &cols);
	// allocates the matrix and checks it
	int (*matrix)[cols] = malloc(rows * sizeof(*matrix));
	if (!matrix)
		return 1;
	int i, j;
	// reads the matrix
	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++)
			scanf("%d", &matrix[i][j]);
	}
	// reads the start and the nr of instructions
	int start_x, start_y;
	scanf("%d %d", &start_x, &start_y);
	int num_instrs;
	scanf("%d", &num_instrs);
	// allocates the array of instructions
	unsigned char *instrs = malloc(num_instrs * sizeof(unsigned char));
	if (!instrs) {
		free(matrix);
		return 1;
	}
	// reads the instructions
	for (i = 0; i < num_instrs; i++)
		scanf("%hhu", &instrs[i]);
	solve_itinerary(rows, cols, matrix, start_x, start_y, instrs, num_instrs);
	free(matrix);
	free(instrs);
	return 0;
}
