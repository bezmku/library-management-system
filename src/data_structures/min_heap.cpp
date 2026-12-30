#include "library_management/data_structures/min_heap.h"

#include <limits>
#include <memory>

namespace library_management {

DueDateEntry::DueDateEntry() : dueAt(0), loanId() {}

DueDateEntry::DueDateEntry(std::time_t dueAt, const std::string &loanId)
		: dueAt(dueAt), loanId(loanId) {}

MinHeap::MinHeap(int initialCapacity)
		: entries(nullptr), heapSize(0), capacity(initialCapacity > 0 ? initialCapacity : 1) {
	entries = new DueDateEntry[capacity];
}

MinHeap::~MinHeap() { delete[] entries; }

void MinHeap::siftUp(int index) {
	while (index > 0) {
		const int parent = (index - 1) / 2;
		const bool entryBeforeParent =
				entries[index].dueAt < entries[parent].dueAt ||
				(entries[index].dueAt == entries[parent].dueAt &&
				 entries[index].loanId < entries[parent].loanId);
		if (!entryBeforeParent) {
			break;
		}
		DueDateEntry temporary = entries[index];
		entries[index] = entries[parent];
		entries[parent] = temporary;
		index = parent;
	}
}

void MinHeap::siftDown(int index) {
	while (true) {
		if (index >= heapSize / 2) {
			return;
		}
		const int left = index * 2 + 1;
		const int right = left + 1;
		int smallest = left;
		if (right < heapSize &&
				(entries[right].dueAt < entries[left].dueAt ||
				 (entries[right].dueAt == entries[left].dueAt &&
					entries[right].loanId < entries[left].loanId))) {
			smallest = right;
		}
		if (entries[index].dueAt < entries[smallest].dueAt ||
				(entries[index].dueAt == entries[smallest].dueAt &&
				 entries[index].loanId <= entries[smallest].loanId)) {
			return;
		}
		DueDateEntry temporary = entries[index];
		entries[index] = entries[smallest];
		entries[smallest] = temporary;
		index = smallest;
	}
}

bool MinHeap::push(const DueDateEntry &entry) {
	if (heapSize == capacity) {
		if (capacity > std::numeric_limits<int>::max() / 2) {
			return false;
		}
		const int newCapacity = capacity * 2;
		std::unique_ptr<DueDateEntry[]> newEntries(new DueDateEntry[newCapacity]);
		for (int index = 0; index < heapSize; ++index) {
			newEntries[index] = entries[index];
		}
		delete[] entries;
		entries = newEntries.release();
		capacity = newCapacity;
	}

	entries[heapSize] = entry;
	siftUp(heapSize);
	++heapSize;
	return true;
}

bool MinHeap::peek(DueDateEntry &output) const {
	if (heapSize == 0) {
		return false;
	}
	output = entries[0];
	return true;
}

bool MinHeap::pop(DueDateEntry &output) {
	if (heapSize == 0) {
		return false;
	}
	output = entries[0];
	--heapSize;
	if (heapSize > 0) {
		entries[0] = entries[heapSize];
		siftDown(0);
	}
	return true;
}

int MinHeap::size() const { return heapSize; }

bool MinHeap::isEmpty() const { return heapSize == 0; }

void MinHeap::clear() { heapSize = 0; }

} // namespace library_management
