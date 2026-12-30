#include "library_management/data_structures/sorting.h"

#include <memory>

namespace library_management {

namespace {

void mergeSortRange(std::string *values, std::string *temporary, int begin,
										int end) {
	if (end - begin < 2) {
		return;
	}

	const int middle = begin + (end - begin) / 2;
	mergeSortRange(values, temporary, begin, middle);
	mergeSortRange(values, temporary, middle, end);

	int left = begin;
	int right = middle;
	int output = begin;
	while (left < middle && right < end) {
		if (values[left] <= values[right]) {
			temporary[output++] = values[left++];
		} else {
			temporary[output++] = values[right++];
		}
	}
	while (left < middle) {
		temporary[output++] = values[left++];
	}
	while (right < end) {
		temporary[output++] = values[right++];
	}
	for (int index = begin; index < end; ++index) {
		values[index] = temporary[index];
	}
}

} // namespace

bool mergeSort(std::string *values, int count) {
	if (count > 0 && values == nullptr) {
		return false;
	}
	if (count <= 1) {
		return true;
	}

	std::unique_ptr<std::string[]> temporary(new std::string[count]);
	mergeSortRange(values, temporary.get(), 0, count);
	return true;
}

} // namespace library_management
