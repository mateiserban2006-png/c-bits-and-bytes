# C Bits & Bytes

Four small C programs about working at the bit and byte level: bit masks, shifts, packed data and raw memory buffers.

| Program | What it does |
|---|---|
| `itinerary` | Walks through a maze whose walls are encoded as bits, following encoded movement instructions |
| `walkie_talkie` | Encrypts a character with XOR, bit reversal and bit stuffing into a 16-bit code |
| `suitcase` | Stores values of different types in one raw memory buffer and retrieves them by index |
| `expenses` | Decodes transactions packed into 32-bit integers and sums the amounts per category for a month |

All programs read from `stdin` and write to `stdout`.

## Build

Requirements: `gcc` and `make` (Linux or WSL).

```bash
make          # builds all four programs
make clean    # removes the executables
```

The code compiles with `-Wall -Wextra` without warnings and has no memory leaks (checked with `valgrind`).

---

## 1. Itinerary - encoded maze walker

### Maze encoding

Every cell of the maze is a number on 4 bits, `0b WSEN`, where each `1` bit is a wall:

| Bit | Value | Wall |
|---|---|---|
| 3 | 8 | West |
| 2 | 4 | South |
| 1 | 2 | East |
| 0 | 1 | North |

### Instruction encoding

Each instruction is a byte:

- the **low 4 bits** are the direction, with the same encoding as the walls (8 = West, 4 = South, 2 = East, 1 = North);
- the **high 4 bits** are a special request:
  - if the first bit is `0`, the next 3 bits say **how many times to repeat** the move (`0` means once);
  - if the first bit is `1`, the next 3 bits say **how many instructions to go back**. The jump happens only the first time; the next time the instruction is reached, it's executed as a normal move.

A move that hits a wall or goes out of the maze is ignored.

### Input / output

```
rows cols
<matrix>
start_x start_y
nr_of_instructions
<instructions>
```

The output is the final position `(x, y)`, where `x` is the column and `y` is the row.

### Example

```bash
$ ./itinerary
2 3
9 1 3
12 4 6
0 0
3
34 4 8
(1, 1)
```

`34 = 0b0010 0010` moves East twice, to `(2, 0)`. `4` moves South to `(2, 1)` and `8` moves West to `(1, 1)`.

### Implementation

- The matrix is allocated dynamically as a pointer to variable-length rows (`int (*matrix)[cols]`), so it can be indexed as `matrix[y][x]`.
- For each instruction, the high bit and the 3-bit count are extracted with shifts and masks (`(instr >> 7) & 1` and `(instr >> 4) & 0x7`).
- Before a move, it checks both the wall of the current cell and the opposite wall of the next cell (for example, East from the current one and West from the next one), plus the edges of the maze.
- A separate array (`special`) remembers which "go back" instructions already made their jump, so the program can't get stuck in an infinite loop.

---

## 2. Walkie Talkie - bit-stuffing cipher

### The algorithm

For a character and a key byte:

1. **XOR** the character with the key.
2. **Reverse** the order of the 8 bits.
3. **Stuff** the bits: for every bit of the result, add next to it an extra bit that is `1` if it matches the bit of the key in the same position, and `0` otherwise. 8 bits become 16.
4. **Swap the two bytes** (big endian) and print the result in hexadecimal.

### Example

```bash
$ ./walkie_talkie
0x41 0x2A
0x2DA2
```

`'A' (0x41) XOR 0x2A = 0x6B = 01101011`, reversed `11010110`. Each bit is paired with its match bit, giving `0xA22D`, and after the byte swap, `0x2DA2`.

### Implementation

`encrypt_message` reverses the bits with a loop that moves bit `i` to position `7 - i`. Then, for each bit `i`, it puts the data bit at position `2i + 1` and the match bit at `2i`, and finally swaps the bytes with `(result >> 8) | (result << 8)`.

---

## 3. Suitcase - typed values in a raw buffer

### The problem

Values of different types and sizes have to be packed one after another into a single block of memory (`void *`), and any of them has to be retrievable later by its index.

| Type code | Type | Printed as |
|---|---|---|
| 1 | `char` | `C` |
| 2 | `int` | `91` |
| 3 | string | `"Hello"` |
| 4 | `uint8_t` | `0x04` |
| 5 | `uint16_t` | `0xCAFE` |

### Example

```bash
$ ./suitcase
4
1 Z
3 4 Test
2 -17
5 0xBEEF
3
2 0 3
-17
Z
0xBEEF
```

The input is the number of objects, then each object as `type value` (strings also have their length), then the number of indices and the indices.

### Memory layout

Every object is stored as a small record:

```
[ int type ][ value ]                         for char, int, uint8_t, uint16_t
[ int type ][ int length + 1 ][ chars... \0 ]  for strings
```

Each value takes exactly its own size (1 byte for a `char`, 2 for a `uint16_t`), with no padding. A `uint8_t *` pointer walks through the buffer, and casts like `*(int *)current` read and write each field.

### Retrieval

`get_items` starts from the beginning of the buffer for every index. It reads each record's type and jumps over it by the right number of bytes (for a string, by its saved length) until it reaches the wanted record. Then it reads and prints the value based on its type.

---

## 4. Expenses - packed transaction decoder

### The encoding

Every transaction is one `uint32_t`, with a byte for each field:

| Byte | Bits | Field |
|---|---|---|
| 3 | 24-31 | month |
| 2 | 16-23 | day |
| 1 | 8-15 | category (1 = Food, 2 = Transport, 3 = Accommodation, 4 = Entertainment) |
| 0 | 0-7 | amount in euros |

### Example

```bash
$ ./expenses
4 8
0x08010164 0x0802030A 0x07050150 0x080A0428
1 : 100
2 : 0
3 : 10
4 : 40
```

The input is the number of transactions and the month, followed by the transactions in hexadecimal. The output is the total for each category in that month (here, August). The third transaction is from July, so it's ignored.

### Implementation

Each field is extracted with a shift and a mask, for example `(transaction >> 24) & 0xFF` for the month and `transaction & 0xFF` for the amount. Only the transactions from the wanted month are decoded further and added to their category.
