#include <stdio.h>
#include <stdint.h>

int main(void)
{
	// reads the number of transactions and the month
	int nr_transactions, wanted_month;
	scanf("%d %d", &nr_transactions, &wanted_month);
	// the amounts spent for every category
	int ID_1 = 0, ID_2 = 0, ID_3 = 0, ID_4 = 0;
	// takes every transaction
	int i;
	for (i = 0; i < nr_transactions; i++) {
		uint32_t transaction;
		scanf("%x", &transaction);
		uint8_t month, ID, amount;
		// extracts every byte
		month = (transaction >> 24) & 0xFF;
		// if the month of the transaction matches the wanted month
		if (month == wanted_month) {
			// extracts the id and the amount
			ID = (transaction >> 8) & 0xFF;
			amount = transaction & 0xFF;
			// adds the amount to the right category
			if (ID == 1)
				ID_1 = ID_1 + amount;
			else if (ID == 2)
				ID_2 = ID_2 + amount;
			else if (ID == 3)
				ID_3 = ID_3 + amount;
			else if (ID == 4)
				ID_4 = ID_4 + amount;
		}
	}
	// prints the amount for each of them
	printf("1 : %d\n", ID_1);
	printf("2 : %d\n", ID_2);
	printf("3 : %d\n", ID_3);
	printf("4 : %d\n", ID_4);
	return 0;
}
