CC = gcc
CFLAGS = -Wall -Wextra -g

TARGETS = itinerary walkie_talkie suitcase expenses

.PHONY: build clean

build: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
