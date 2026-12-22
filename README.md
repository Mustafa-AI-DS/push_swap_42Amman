*This project has been created as part of the 42 curriculum by mabughar, yjarrar.*

# Push_swap

## Description

Push_swap is an algorithmic project written in C that aims to sort
a list of integers in ascending order using two stacks (A and B)
and a limited set of 11 operations.

The objective is to generate a valid sequence of sorting instructions
while minimizing the total number of operations.

The project implements four sorting strategies: Simple, Medium,
Complex, and Adaptive. It also provides a disorder calculation
system and an optional benchmark mode.

The stacks are implemented using doubly linked lists, allowing
efficient insertion, removal, rotation, and reverse rotation
through pointer manipulation.

## Instructions

### Compilation

To compile the project, run:

```bash
make
```

This generates an executable named `push_swap`.

To remove object files:

```bash
make clean
```

To remove object files, the library, and the executable:

```bash
make fclean
```

To rebuild the project:

```bash
make re
```

### Usage

Run the program by providing a list of integers:

```bash
./push_swap 4 1 3 2
```

Numbers can also be provided inside a quoted argument:

```bash
./push_swap "4 1 3 2"
```

The program prints the operations required to sort the input.

### Strategy Selection

The following flags allow the user to select a sorting strategy:

| Flag | Strategy | Operation complexity |
| --- | --- | --- |
| --simple | Minimum extraction | O(n^2) |
| --medium | Chunk-based sorting | O(n sqrt(n)) |
| --complex | Binary radix sort | O(n log n) |
| --adaptive | Disorder-based selection | Depends on disorder |

Examples:

```bash
./push_swap --simple 4 1 3 2
./push_swap --medium 4 1 3 2
./push_swap --complex 4 1 3 2
./push_swap --adaptive 4 1 3 2
```

Adaptive is the default strategy when no strategy flag is provided.

### Benchmark Mode

The `--bench` flag enables benchmark statistics.

```bash
./push_swap --bench --adaptive 4 1 3 2
```

The benchmark displays:

- Initial disorder percentage with two decimal places.
- Selected sorting strategy.
- Theoretical operation complexity.
- Total number of operations.
- Individual counts of all 11 operations.

Sorting instructions are printed to standard output (stdout).
Benchmark statistics are printed to standard error (stderr).

### Testing with the Checker

The generated operations can be verified using the provided checker.
Place the campus-provided `checker_linux` in the local project
directory before running these commands (it is not project source):

```bash
ARG="4 1 3 2"
./push_swap $ARG | ./checker_linux $ARG
```

The expected result is `OK`.

To count the number of generated operations:

```bash
./push_swap $ARG | wc -l
```

To save benchmark statistics separately:

```bash
./push_swap --bench $ARG 2> benchmark.txt | ./checker_linux $ARG
```

## Data Structures

The project uses a doubly linked list to represent each stack.

Each node contains:

- The original integer value.
- The assigned rank.
- A pointer to the next node.
- A pointer to the previous node.

Each stack contains:

- The number of elements.
- A pointer to the top node.
- A pointer to the bottom node.
- A pointer to the shared benchmark structure when enabled.

This representation allows stack operations to be performed
in constant time without allocating additional nodes during sorting.

## Implemented Operations

| Operation | Description |
| --- | --- |
| sa | Swap the first two elements of stack A |
| sb | Swap the first two elements of stack B |
| ss | Perform sa and sb |
| pa | Push the top element of B to A |
| pb | Push the top element of A to B |
| ra | Rotate stack A |
| rb | Rotate stack B |
| rr | Rotate both stacks |
| rra | Reverse rotate stack A |
| rrb | Reverse rotate stack B |
| rrr | Reverse rotate both stacks |

## Input Parsing and Validation

The program validates command-line arguments before sorting.

It rejects:

- Non-integer arguments.
- Empty numeric arguments.
- Values outside the signed 32-bit integer range.
- Duplicate integer values.
- Multiple strategy flags.
- Repeated benchmark flags.

Valid integers are stored in stack A in their original input order.

In case of an error, the program releases allocated memory
and prints `Error` to standard error.

## Rank Assignment

Before sorting, every integer receives a rank representing
its position in ascending order.

For n distinct integers, ranks range from 0 to n - 1.

For example:

Original values: 40, -10, 70, 20

Assigned ranks: 2, 0, 3, 1

Ranking preserves the relative ordering of the original values
and provides a compact, nonnegative representation for the
Medium and Complex algorithms.

The implemented rank assignment performs O(n^2) comparisons
and uses O(1) auxiliary space.

## Sorting Algorithms

### Shared small-stack base case

All three strategies first return immediately if the input is already
sorted. For two to five elements, they use a shared small-stack routine
in `small_sort.c`. Two elements need at most one swap. Three elements
are sorted by moving the maximum to the bottom, then swapping the top
two if necessary (at most two instructions). Four and five elements
are handled by extracting minima into B until three remain, sorting
those three, then restoring the minima. This costs at most ten
instructions for five elements. The selected strategy remains the
one requested by the user or chosen by Adaptive; this is its common
constant-size base case and does not change its asymptotic bound.

### 1. Simple Strategy - O(n^2)

The Simple strategy uses a minimum extraction algorithm
inspired by Selection Sort.

It repeatedly searches stack A for its smallest element.
The position of that element is used to determine whether
rotation or reverse rotation requires fewer operations.

The minimum element is then moved to the top and pushed into
stack B.

This process continues until only the largest element remains
in stack A.

Finally, all elements from B are pushed back to A, producing
an ascending order.

Complexity justification:

For a stack containing m elements, bringing its minimum
to the top requires at most floor(m / 2) rotations.

Repeating this process for decreasing stack sizes, followed
by the push operations, gives an O(n^2) upper bound on
the number of generated Push_swap instructions.

The algorithm uses O(1) auxiliary space beyond the two stacks.

This strategy was selected because it is straightforward,
easy to verify, and suitable as a baseline sorting algorithm.

### 2. Medium Strategy - O(n sqrt(n))

The Medium strategy uses chunk-based sorting.

The chunk size is calculated as the ceiling of the square
root of the number of elements.

Ranks are divided into consecutive ranges. The algorithm
processes these ranges from the lowest ranks to the highest.

For each chunk, the algorithm searches from both ends of
stack A to find the nearest element belonging to the current
rank range.

The selected element is moved to the top using the cheaper
rotation direction and pushed into stack B.

After all chunks have been transferred, B contains consecutive
rank blocks in descending chunk order. During restoration, the
largest remaining rank is exactly `b->size - 1`. The algorithm
searches for that rank from both ends of B, uses the cheaper
rotation direction, and pushes it to A. It does not undo the
rotations: rotating a stack changes its starting point but preserves
its circular order. Each rank block remains consecutive in that
circular order, even when it wraps across the top and bottom.

Complexity justification:

Let k = ceil(sqrt(n)) be the chunk size. There are ceil(n/k)
chunks. During the pushing phase, each extraction chooses the
nearest eligible node on the circular stack. Consecutive extractions
in one direction cross fresh gaps between eligible nodes. When the
search reverses direction, the rotation cost is no greater than
the fresh gap it would otherwise have crossed in the previous
direction. That gap is not charged again for another reversal:
the next reversal crosses it to reach the next eligible node on
that side. The sum of fresh gaps is O(n), so the rotations for
one chunk are O(n) amortized, plus one push per eligible node.
Across all chunks this gives O(n^2/k + n) operations.

During restoration, the current highest-rank block contains at most
k elements and is consecutive in the circular order of B. The top
of B is inside that block or immediately after it, since the last
extraction removed an element from that block. When the block is
exhausted, the next block starts at the new top. Consequently, the
maximum can always be reached in at most k rotations. Each extraction
costs O(k) operations, including its push. The restore phase costs
O(nk). Together the operation bound is O(n^2/k + nk), or
O(n sqrt(n)) for k = ceil(sqrt(n)).

The algorithm uses O(1) auxiliary space beyond the two stacks.

This strategy was selected because it groups nearby ranks instead of
searching for one specific minimum at a time. Preserving circular
order removes the need to undo rotations during restoration.

### 3. Complex Strategy - O(n log n)

The Complex strategy uses Least Significant Digit (LSD)
Binary Radix Sort.

After assigning ranks, the algorithm calculates the number
of bits required to represent the maximum rank.

It processes binary positions from the least significant bit.
For each bit, `radix_a` examines the elements initially in A:
zero-bit elements are pushed into B, and one-bit elements are
rotated in A. Unlike the basic radix algorithm, it does not
immediately return every element from B.

If another bit remains, `prepare_b` examines B for that next bit.
Elements with a one at that bit are pushed back to A; elements
with a zero stay in B through `rb`. On the next pass, A is
processed normally. This avoids unnecessary `pa` and `pb`
operations for consecutive zero bits.

After each pass, the logical sequence consists of B read from
bottom to top, followed by A read from top to bottom. Within
both bit groups, the order from the previous pass is preserved.
Preparing B retains this stability: the one-bit elements moved
from B go ahead of the previous A elements, and rotations of B
preserve the relative order of its retained zero-bit elements.
New zero-bit elements from A are pushed above those retained in
B, preserving the reversed representation. After the last bit,
all remaining elements in B are pushed back to A. The resulting
stack is sorted by every bit, so it is sorted by rank.

Complexity justification:

The maximum rank is n - 1, requiring O(log n) bits. Each pass
examines at most n elements in A and at most n in B for the
next pass. Each examination generates at most one instruction.
The final restoration uses at most n pushes. Therefore, the
number of generated instructions is O(n log n). The algorithm
uses O(1) auxiliary space beyond the two stacks.

Binary Radix Sort was selected for its predictable performance
and compatibility with compact nonnegative ranks. Retaining
consecutive-zero elements in B reduces its fixed operation cost.

### 4. Adaptive Strategy

The Adaptive strategy automatically selects one of the
three implemented algorithms according to the disorder
of the original input.

Disorder is calculated by comparing every pair of elements.

An inversion occurs when a larger number appears before
a smaller number.

The disorder metric is calculated as:

disorder = number of inversions / total number of pairs

For n elements:

total number of pairs = n * (n - 1) / 2

Disorder ranges from 0 to 1.

The selection thresholds follow the requirements of the
project subject:

| Disorder | Selected strategy | Operation complexity |
| --- | --- | --- |
| d < 0.2 | Simple | O(n^2) |
| 0.2 <= d < 0.5 | Medium | O(n sqrt(n)) |
| d >= 0.5 | Complex | O(n log n) |

Low-disorder inputs use the baseline minimum extraction method.

Medium-disorder inputs use chunk-based sorting to reduce
the cost of individual extractions.

High-disorder inputs use Binary Radix Sort because of its
predictable O(n log n) operation bound.

Disorder is measured before any sorting operations are performed.

The disorder calculation itself performs O(n^2) comparisons
and requires O(1) auxiliary space.

An important distinction is that the complexity requirements
of this project concern the number of generated Push_swap
instructions, rather than every CPU operation.

Rank assignment and disorder calculation do not generate
Push_swap instructions, although they contribute to the
overall CPU execution time.

## Benchmark Implementation

The selected strategy is reported even when it uses the shared
small-stack base case.

The benchmark system uses a shared structure containing
a total operation counter and an array of 11 individual
operation counters.

Both stacks reference the same benchmark structure.

Every emitted sorting instruction is recorded through a
common output function.

When sorting finishes, the collected statistics are printed
to standard error without interfering with the sequence of
sorting operations sent to standard output.

## Memory Management

Nodes are dynamically allocated during input parsing.

The sorting operations manipulate existing nodes and do not
allocate additional nodes.

All dynamically allocated strings and stack nodes are
released when they are no longer needed.

The two stacks require O(n) storage in total, while the
sorting strategies use O(1) additional working space.

## Resources

References and further reading:

- Push_swap subject: Understanding the project requirements.
- Google: Researching C programming concepts.
- Youtube: Understanding sorting algorithms, their complexity, and how they work.
- AI: Assisting with learning new concepts, compilation errors

### AI Usage

AI was used during learning process
to assist with:

- Understanding the project requirements.
- Understanding the new concepts.
- Preparing test cases and reviewing project requirements.
- Checking some points from our code.

## Team Contributions

### mabughar

- Implemented command-line argument processing and flag identification.
- Developed input parsing and validation, including duplicate detection,
  integer overflow checks, and string-to-integer conversion.
- Implemented the doubly linked list structure used to represent the stacks.
- Managed stack initialization, node creation, insertion, and memory cleanup.
- Implemented all eleven Push_swap operations.
- Developed the Libft helper functions required for input processing.

### yjarrar

- Developed and implemented the four sorting strategies:
  Simple, Medium, Complex, and Adaptive.
- Implemented rank assignment and disorder calculation.
- Worked on optimizing sorting algorithms to reduce the number
  of generated operations.
- Implemented the benchmarking system, including total and individual
  operation counting, disorder reporting, and strategy reporting.

### Shared Contributions

- Testing and debugging the program.
- Verifying sorting correctness and algorithm performance.
- Ensuring compliance with the project requirements and the 42 Norm.
- Preparing the project documentation and reviewing the implementation.
