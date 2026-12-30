#ifndef LIBRARY_MANAGEMENT_SORTING_H
#define LIBRARY_MANAGEMENT_SORTING_H

#include <string>

namespace library_management {

// Stable O(n log n) time, O(n) auxiliary-space merge sort using a raw array.
// Returns false for a null array when count is positive; otherwise true.
bool mergeSort(std::string *values, int count);

} // namespace library_management

#endif