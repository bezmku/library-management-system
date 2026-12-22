#ifndef LIBRARY_MANAGEMENT_SORTING_H
#define LIBRARY_MANAGEMENT_SORTING_H

#include <string>

namespace library_management {

// Stable O(n log n) merge sort using a temporary raw array.
// Returns false for a null array when count is positive; otherwise true.
bool mergeSort(std::string *values, int count);

} // namespace library_management

#endif