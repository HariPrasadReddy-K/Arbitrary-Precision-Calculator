# Arbitrary Precision Calculator (APC) in C

## 📌 Description

The Arbitrary Precision Calculator (APC) is a C-based application designed to perform arithmetic operations on large integers that exceed the storage capacity of traditional built-in data types.

The project uses a **Doubly Linked List (DLL)** to represent large numbers, where each node stores an individual digit. Arithmetic operations are performed digit by digit using mathematical algorithms, overcoming the limitations of fixed-size integer data types.

The calculator supports addition, subtraction, multiplication, and division of positive and negative integers through a command-line interface.

---

## 🚀 Features

- Supports large integers beyond the range of built-in data types.
- Implements arithmetic operations using doubly linked lists.
- Supports addition, subtraction, multiplication, and division.
- Handles positive and negative integers.
- Implements carry and borrow mechanisms.
- Uses grade-school multiplication with partial-product accumulation.
- Implements digit-by-digit integer long division.
- Handles numbers with unequal lengths.
- Automatically removes leading zeroes.
- Supports command-line arguments.
- Performs operand and operator validation.
- Detects division-by-zero errors.
- Uses dynamic memory allocation.
- Implements modular programming.
- Supports automated compilation using Makefile.

---

## 🛠️ Technologies Used

| Technology | Description |
|------------|-------------|
| Programming Language | C |
| Data Structure | Doubly Linked List |
| Compiler | GCC |
| Build Tool | GNU Make |
| Interface | Command Line Interface (CLI) |
| Memory Management | malloc(), free() |
| Programming Approach | Modular Programming |

---

## 📂 Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── apc.h
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── compare.c
├── dll_operations.c
├── makefile
├── .gitignore
└── README.md
```

| File | Description |
|------|-------------|
| `main.c` | Main driver, input validation, sign handling and operation selection |
| `apc.h` | Structure definitions, macros and function declarations |
| `addition.c` | Implements addition of large integers |
| `subtraction.c` | Implements subtraction of large integers |
| `multiplication.c` | Implements multiplication using partial-product accumulation |
| `division.c` | Implements digit-by-digit integer long division |
| `compare.c` | Compares the magnitudes of two numbers |
| `dll_operations.c` | Implements doubly linked list operations |
| `makefile` | Automates compilation and linking |
| `.gitignore` | Excludes generated files from version control |
| `README.md` | Project documentation |

---

## 🔗 Data Structure

The calculator uses a Doubly Linked List to represent large integers.

Each node contains three fields:

```c
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;
```

- `prev` : Pointer to the previous node.
- `data` : Stores an individual digit.
- `next` : Pointer to the next node.

### Representation of a Number

Consider the number:

```text
12345
```

Doubly linked list representation:

```text
Head                              Tail
  |                                 |
  v                                 v
NULL <- [1] <-> [2] <-> [3] <-> [4] <-> [5] -> NULL
```

- Head points to the Most Significant Digit (MSD).
- Tail points to the Least Significant Digit (LSD).
- Each node stores a single decimal digit.
- Bidirectional traversal simplifies arithmetic operations.
- Number size is limited by available memory rather than fixed integer capacity.

---

## 🧠 Working Principle

```text
            Start
              |
              v
   Read Command Line Arguments
              |
              v
       Validate Inputs
              |
              v
      Identify Operand Signs
              |
              v
   Convert Strings into DLLs
              |
              v
      Remove Leading Zeroes
              |
              v
     Identify the Operator
              |
              v
   Perform Arithmetic Operation
              |
              v
      Determine Result Sign
              |
              v
        Display Result
              |
              v
    Free Allocated Memory
              |
              v
             End
```

The calculator does not convert the entire input into a built-in integer type. Instead, it processes individual digits using doubly linked lists.

---

## 🧩 Module Description

### 1. Main Module (`main.c`)

The main module controls the overall execution of the calculator.

#### Responsibilities

- Accepts command-line arguments.
- Validates the number of arguments.
- Validates operands and operators.
- Identifies positive and negative operands.
- Converts input strings into doubly linked lists.
- Removes unnecessary leading zeroes.
- Selects the appropriate arithmetic operation using a switch statement.
- Determines the sign of the result.
- Displays the final result.
- Releases dynamically allocated memory on normal completion.

---

### 2. Header File (`apc.h`)

The header file contains common declarations and definitions used across the project.

#### Contents

- Standard library header files.
- Doubly linked list structure.
- Function prototypes.
- Status macros.

```c
#define SUCCESS 0
#define FAILURE -1
```

Using a common header file improves modularity, code organization and maintainability.

---

### 3. Doubly Linked List Operations (`dll_operations.c`)

This module contains reusable functions for creating and manipulating doubly linked lists.

| Function | Description |
|----------|-------------|
| `digit_to_list()` | Converts operand strings into doubly linked lists |
| `dl_insert_first()` | Inserts a node at the beginning |
| `dl_insert_last()` | Inserts a node at the end |
| `dl_delete_list()` | Deletes the entire linked list |
| `print_list()` | Displays the linked list |
| `leading_zeroes()` | Removes unnecessary leading zeroes |
| `valid_operand()` | Validates the input operand |

Dynamic memory allocation is used to create nodes according to the number of digits in each operand.

---

### 4. Comparison Module (`compare.c`)

The comparison module compares the magnitudes of two large integers.

#### Algorithm

1. Count the number of digits in both linked lists.
2. Compare the lengths of the lists.
3. If the lengths are different, the number with more digits is greater.
4. If the lengths are equal, compare individual digits from head to tail.
5. Return the comparison result.

| Return Value | Description |
|--------------|-------------|
| `1` | First operand is greater |
| `0` | Both operands are equal |
| `-1` | Second operand is greater |

The comparison function is used in signed arithmetic and division operations.

---

## ➕ Arithmetic Operations

### 1. Addition (`addition.c`)

Addition is performed using the traditional digit-by-digit addition algorithm.

#### Algorithm

1. Start traversing both lists from their tail nodes.
2. Add corresponding digits along with the previous carry.
3. Calculate the result digit and carry.
4. Insert the result digit at the beginning of the result list.
5. Move towards the previous nodes.
6. Continue until both operands are processed.
7. Insert the remaining carry, if present.

#### Formula

```c
sum = digit1 + digit2 + carry;
carry = sum / 10;
digit = sum % 10;
```

#### Example

```text
    999
  + 123
  -----
   1122
```

#### Time Complexity

- O(max(n, m))

#### Space Complexity

- O(max(n, m))

Where `n` and `m` represent the number of digits in the operands.

---

### 2. Subtraction (`subtraction.c`)

Subtraction is implemented using the borrow mechanism.

The larger magnitude is passed as the first operand after comparison.

#### Algorithm

1. Compare the magnitudes of both operands.
2. Start traversal from the tail nodes.
3. Subtract corresponding digits along with the previous borrow.
4. If the result is negative, add 10 and set the borrow.
5. Insert the result digit at the beginning of the result list.
6. Continue until all digits are processed.
7. Remove unnecessary leading zeroes.

#### Example

```text
   1000
 -    1
 ------
    999
```

#### Time Complexity

- O(max(n, m))

#### Space Complexity

- O(max(n, m))

---

### 3. Multiplication (`multiplication.c`)

Multiplication is implemented using the traditional grade-school multiplication algorithm with doubly linked lists.

Instead of storing all partial products simultaneously, the implementation maintains an accumulated result and uses temporary lists to calculate and add each partial product.

#### Algorithm

1. Start from the least significant digit of the second operand.
2. Multiply each digit of the first operand by the current digit of the second operand.
3. Calculate the product digit and carry.
4. Store the partial product in a temporary linked list.
5. Append zeroes according to the decimal position.
6. Add the partial product to the accumulated result using the addition function.
7. Delete the previous temporary lists.
8. Update the accumulated result.
9. Repeat until all digits of the second operand are processed.

#### Formula

```c
product = digit1 * digit2 + carry;
carry = product / 10;
digit = product % 10;
```

#### Example

```text
       123
     x  45
    -------
       615
      4920
    -------
      5535
```

#### Key Highlights

- Uses digit-by-digit multiplication.
- Implements carry propagation.
- Handles decimal position shifting.
- Reuses the addition module.
- Maintains an accumulated result.
- Does not retain all partial-product lists simultaneously.
- Releases temporary linked lists after successful accumulation.

#### Complexity

The digit multiplication phase performs O(n × m) digit multiplications.

The overall runtime also includes the cost of adding shifted partial products to the accumulated result.

- Space Complexity: O(n + m)

---

### 4. Division (`division.c`)

Division is implemented using the digit-by-digit long division algorithm.

Rather than repeatedly subtracting the divisor from the entire dividend, the algorithm determines one quotient digit at a time.

#### Algorithm

1. Check whether the divisor is zero.
2. Start traversing the dividend from its head node.
3. Append the current digit to a temporary remainder list.
4. Compare the partial remainder with the divisor.
5. Repeatedly subtract the divisor while the remainder is greater than or equal to the divisor.
6. Count the number of successful subtractions.
7. Insert the count into the quotient linked list.
8. Move to the next dividend digit.
9. Continue until all digits are processed.
10. Remove leading zeroes from the quotient.
11. Release temporary memory.

#### Example

```text
1000 / 25 = 40
```

#### Key Highlights

- Implements digit-by-digit long division.
- Reuses comparison and subtraction modules.
- Avoids repeated subtraction from the entire dividend.
- Performs at most nine successful subtractions per quotient digit.
- Handles division-by-zero conditions.
- Supports integer division.
- Truncates fractional results towards zero.

#### Time Complexity

- O(n × m)

#### Space Complexity

- O(n + m)

Where `n` is the number of dividend digits and `m` is the number of divisor digits.

---

## ➖ Sign Handling

The calculator supports both positive and negative integers.

For addition and subtraction, the appropriate operation is selected based on operand signs and their relative magnitudes.

For multiplication and division, the result sign is determined using the bitwise XOR operator.

```c
neg_result = neg1 ^ neg2;
```

| Operand 1 | Operand 2 | Multiplication / Division Result |
|-----------|-----------|----------------------------------|
| Positive | Positive | Positive |
| Positive | Negative | Negative |
| Negative | Positive | Negative |
| Negative | Negative | Positive |

A zero result is always displayed without a negative sign.

---

## 🔨 Compilation and Execution

### Prerequisites

- GCC Compiler
- GNU Make
- Linux / Ubuntu / WSL

### Compile Using Makefile

```bash
make
```

The executable file generated is:

```text
apc
```

### Compiler Flags

```makefile
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
```

### Manual Compilation

```bash
gcc main.c addition.c subtraction.c multiplication.c division.c compare.c dll_operations.c -o apc
```

### Clean Generated Files

```bash
make clean
```

---

## ▶️ Usage

### Syntax

```bash
./apc <operand1> <operator> <operand2>
```

### Supported Operators

| Operator | Operation |
|----------|-----------|
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `x` | Multiplication |
| `X` | Multiplication |
| `/` | Division |

> Note: When using the `*` operator in Linux, enclose it within quotes or escape it to prevent shell wildcard expansion.

```bash
./apc 123 '*' 456
```

Or:

```bash
./apc 123 x 456
```

---

## 🧪 Sample Input and Output

### Addition

```bash
./apc 123456789 + 987654321
```

Output:

```text
Result: 1111111110
```

### Subtraction

```bash
./apc 1000000000 - 1
```

Output:

```text
Result: 999999999
```

### Multiplication

```bash
./apc 12345 x 678
```

Output:

```text
Result: 8369910
```

### Division

```bash
./apc 1000 / 25
```

Output:

```text
Result: 40
```

### Large Integer Calculation

```bash
./apc 999999999999999999999999999999 + 1
```

Output:

```text
Result: 1000000000000000000000000000000
```

### Negative Number Addition

```bash
./apc -100 + 50
```

Output:

```text
Result: -50
```

### Negative Number Subtraction

```bash
./apc -100 - 50
```

Output:

```text
Result: -150
```

### Negative Number Multiplication

```bash
./apc -100 x -5
```

Output:

```text
Result: 500
```

### Negative Number Division

```bash
./apc -17 / 5
```

Output:

```text
Result: -3
```

### Leading Zero Handling

```bash
./apc 000123 + 0007
```

Output:

```text
Result: 130
```

---

## ⚠️ Input Validation and Error Handling

### Invalid Operand

```bash
./apc 123a + 456
```

Output:

```text
Invalid Operand
```

### Invalid Operator

```bash
./apc 100 % 20
```

Output:

```text
Invalid Operator
```

### Division by Zero

```bash
./apc 100 / 0
```

Output:

```text
Error: Division by zero
```

### Invalid Number of Arguments

```bash
./apc
```

Output:

```text
Usage: ./apc operand1 operator operand2
```

The calculator validates:

- Number of command-line arguments.
- Operand format.
- Supported arithmetic operators.
- Optional leading signs.
- Invalid characters.
- Division-by-zero conditions.

---

## 🧹 Memory Management

The project uses dynamic memory allocation to create linked list nodes.

```c
Dlist *new = malloc(sizeof(Dlist));
```

Memory management is an important part of the implementation.

### Memory Management Techniques

- Dynamically allocates memory based on the number of digits.
- Removes unnecessary leading-zero nodes.
- Frees temporary partial-product lists.
- Frees previous accumulated results.
- Releases temporary remainder lists during division.
- Deletes operand and result lists on normal completion.
- Resets head and tail pointers after list deletion.

The list insertion functions check for memory allocation failures. More comprehensive allocation-failure handling and cleanup remain areas for improvement.

---

## 📊 Advantages

- Overcomes fixed-size integer limitations.
- Supports large integer calculations.
- Flexible memory allocation.
- Efficient bidirectional traversal.
- Reusable linked list operations.
- Modular and maintainable code structure.
- Reduced temporary list retention during multiplication.
- Reusable arithmetic functions.
- Automated compilation using Makefile.

---

## 🔑 Key Challenges

- Representing large integers using linked lists.
- Managing head and tail pointers.
- Handling operands with unequal lengths.
- Implementing carry propagation during addition.
- Managing borrow operations during subtraction.
- Implementing multiplication with partial-product accumulation.
- Handling position shifting during multiplication.
- Implementing digit-by-digit integer long division.
- Managing positive and negative operand combinations.
- Removing unnecessary leading zeroes.
- Managing dynamically allocated memory.
- Handling invalid inputs and arithmetic edge cases.

---

## 📚 Concepts Used

- Advanced C Programming
- Structures and typedef
- Doubly Linked Lists
- Pointers
- Pointer to Pointer
- Dynamic Memory Allocation
- Command Line Arguments
- Header Files
- Modular Programming
- String Manipulation
- Bitwise Operators
- Arithmetic Algorithms
- Input Validation
- Memory Management
- Makefile
- Compilation and Linking

---

## 🎯 Learning Outcomes

Through this project, I gained practical experience in implementing arithmetic operations on large integers using doubly linked lists.

The project strengthened my understanding of:

- Advanced C programming and data structures.
- Dynamic memory allocation and deallocation.
- Linked list traversal and manipulation.
- Pointer and pointer-to-pointer concepts.
- Designing digit-by-digit arithmetic algorithms.
- Implementing multiplication using partial-product accumulation.
- Implementing long division using comparison and subtraction.
- Handling signed integers and arithmetic edge cases.
- Developing reusable and modular software components.
- Debugging pointer-related and memory-related issues.
- Building multi-file C applications using GCC and Makefile.

---

## 🚧 Limitations

- Supports only integer arithmetic.
- Division returns only the integer quotient.
- Floating-point calculations are not supported.
- Modulus operation is not implemented.
- Performance depends on the number of digits and available memory.
- Allocation-failure handling can be improved.

---

## 🔮 Future Enhancements

- Implement modulus and remainder operations.
- Add floating-point and decimal arithmetic.
- Implement power and square root operations.
- Optimize multiplication and division algorithms.
- Reduce temporary memory allocations.
- Implement automated unit testing.
- Improve memory allocation failure handling.
- Add an interactive menu-driven interface.
- Develop a graphical user interface.

---

## ⭐ Conclusion

The Arbitrary Precision Calculator demonstrates the practical application of advanced C programming, doubly linked lists, dynamic memory management, and arithmetic algorithms.

By representing large integers as linked lists and processing individual digits, the calculator overcomes the limitations of traditional fixed-size integer data types.

This project provides a strong foundation in data structures, algorithm design, modular programming, and efficient memory management.

---



## 👨‍💻 Author

**Hari Prasad Reddy**
