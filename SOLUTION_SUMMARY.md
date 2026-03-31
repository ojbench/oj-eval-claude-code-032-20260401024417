# Problem 032 Solution Summary

## Problem Description
Implement a Python-like list in C++ with the following requirements:
- Support nested lists (unlimited depth)
- Reference semantics for assignment and copy construction
- Operations: `append()`, `pop()`, `operator[]`, `operator<<`
- O(1) time complexity for all operations

## Solution Design

### Key Design Decisions

1. **Dual Nature of pylist**: Each pylist can be either:
   - An integer value (stored via `shared_ptr<int>`)
   - A list container (stored via `shared_ptr<ListData>`)

2. **Reference Semantics**: Used `shared_ptr` to ensure that assignment and copy construction share the same underlying data, rather than creating independent copies.

3. **Nested Lists**: Stored elements as `vector<pylist>`, allowing each element to be either an int or another list.

4. **Element Assignment**: Implemented both `operator=(const pylist&)` and `operator=(int)` to support assigning either type to list elements.

### Implementation Details

```cpp
class pylist {
private:
    struct ListData {
        std::vector<pylist> elements;
    };

    std::shared_ptr<ListData> data;    // For list container
    std::shared_ptr<int> int_ptr;      // For int values

public:
    // Constructor for list
    pylist() : data(std::make_shared<ListData>()), int_ptr(nullptr) {}

    // Constructor for int
    pylist(int value) : data(nullptr), int_ptr(std::make_shared<int>(value)) {}

    // Key operations...
};
```

### Time Complexity Analysis
- `append()`: O(1) - vector push_back is amortized O(1)
- `pop()`: O(1) - vector pop_back is O(1)
- `operator[]`: O(1) - direct vector indexing

## Test Results

### Local Testing
Tested with the provided sample code. Output matched expected results perfectly.

### Online Judge Results
- **Submission ID**: 766767
- **Status**: Accepted
- **Score**: 100/100
- **Test Points**: All 8 test points passed
  - Test 1-2: Basic operations (vector-like usage)
  - Test 3-4: List output and reference semantics
  - Test 5-6: Nested lists
  - Test 7-8: Comprehensive testing

### Resource Usage
- Max Memory: 81.6 MB
- Total Time: 5220 ms across all test points
- All tests completed well within limits (2000 ms per test, 512 MB memory)

## Submission Statistics
- **Total Submissions**: 1
- **First Attempt**: Success (100/100)
- **Remaining Attempts**: 4

## Files in Repository
- `src.hpp`: The complete pylist implementation
- `test_main.cpp`: Local test program (from problem description)
- `test_program`: Compiled test executable
- `submit_acmoj/acmoj_client.py`: Modified to add submit_code method
- `SOLUTION_SUMMARY.md`: This file

## Conclusion
Successfully implemented a Python-like list in C++ that:
- Supports unlimited nested lists
- Uses reference semantics (shared state on assignment)
- Provides O(1) operations for append, pop, and indexing
- Passes all 8 OJ test points with perfect score on first attempt
