# Singly Linked List in C

A singly linked list written from scratch in C11, with no dependencies.
Each node owns exactly one successor and the last node points to `NULL`.
The list struct caches its element count, so reading the size is `O(1)`.

## Implemented so far

| Function | What it does | Complexity |
|---|---|---|
| `cds_sll_init` | Prepare an empty list | `O(1)` |
| `cds_sll_push_front` | Insert at the front | `O(1)` |
| `cds_sll_push_back` | Insert at the back | `O(n)` |
| `cds_sll_insert_at` | Insert at a given index | `O(n)` |

Removal, search and traversal helpers are not written yet — see
[Roadmap](#roadmap).

## Building

```bash
make        # builds ./demo
make run    # builds and runs the demo
make asan   # same demo under AddressSanitizer + UndefinedBehaviorSanitizer
make clean
```

Requires `gcc` or `clang` and `make`. Nothing else.

## Demo output

```
after init:            []  (size = 0)
push_back 10, 20:      [10 -> 20]  (size = 2)
push_front 5:          [5 -> 10 -> 20]  (size = 3)
insert_at index 1 = 7: [5 -> 7 -> 10 -> 20]  (size = 4)
insert_at end = 99:    [5 -> 7 -> 10 -> 20 -> 99]  (size = 5)
insert_at index 100:   rejected with CDS_ERR_RANGE
```

## Usage

```c
#include <stdio.h>
#include "list_singly.h"

int main(void)
{
    cds_sll list;

    cds_sll_init(&list);
    cds_sll_push_back(&list, 10);
    cds_sll_push_back(&list, 20);
    cds_sll_push_front(&list, 5);      /* 5 -> 10 -> 20        */
    cds_sll_insert_at(&list, 1, 7);    /* 5 -> 7 -> 10 -> 20   */

    printf("%zu\n", list.size);        /* 4 */
    return 0;
}
```

## Design notes

- **Naming.** Every public symbol starts with `cds_sll_`, followed by the
  operation.
- **Ownership.** The `cds_sll` struct belongs to the caller and can live on the
  stack. Only the nodes are heap allocated.
- **Errors.** Anything that can fail returns a `cds_status`. `CDS_OK` is `0`,
  so `if (cds_sll_push_back(&list, 1) != CDS_OK)` is the idiomatic check.
- **Initialisation.** Call `cds_sll_init` first. Operating on an uninitialised
  list is undefined behaviour, not a detected error.
- **Index rules.** `insert_at` accepts `0 .. size`; passing `size` appends.
  Anything larger returns `CDS_ERR_RANGE` and leaves the list untouched.

## Roadmap

- [x] `init`, `push_front`, `push_back`, `insert_at`
- [ ] `get_at`, `set_at`, `contains`
- [ ] `remove_at`, `remove_value`
- [ ] `size`, `is_empty`, `clear`, `print`

Until `clear` and `print` exist, the demo in [main.c](main.c) uses two local
helpers of its own for printing and freeing.

## License

MIT
