#include "library_management/data_structures/hash_table.h"

namespace library_management {

HashTable::Entry::Entry(const std::string &key, const std::string &value)
		: key(key), value(value), next(nullptr) {}

HashTable::HashTable(int initialBucketCount)
		: buckets(nullptr), bucketCount(initialBucketCount > 0 ? initialBucketCount : 101),
			entryCount(0) {
	buckets = new Entry *[bucketCount];
	for (int index = 0; index < bucketCount; ++index) {
		buckets[index] = nullptr;
	}
}

HashTable::~HashTable() {
	clear();
	delete[] buckets;
}

unsigned long HashTable::hashKey(const std::string &key) const {
	unsigned long hash = 5381;
	for (std::string::size_type index = 0; index < key.size(); ++index) {
		hash = ((hash << 5) + hash) + static_cast<unsigned char>(key[index]);
	}
	return hash;
}

bool HashTable::put(const std::string &key, const std::string &value) {
	if (key.empty()) {
		return false;
	}

	const int bucket = static_cast<int>(hashKey(key) % bucketCount);
	Entry *current = buckets[bucket];
	while (current != nullptr) {
		if (current->key == key) {
			current->value = value;
			return true;
		}
		current = current->next;
	}

	Entry *newEntry = new Entry(key, value);
	newEntry->next = buckets[bucket];
	buckets[bucket] = newEntry;
	++entryCount;
	return true;
}

bool HashTable::get(const std::string &key, std::string &output) const {
	if (key.empty()) {
		return false;
	}

	const int bucket = static_cast<int>(hashKey(key) % bucketCount);
	const Entry *current = buckets[bucket];
	while (current != nullptr) {
		if (current->key == key) {
			output = current->value;
			return true;
		}
		current = current->next;
	}
	return false;
}

bool HashTable::remove(const std::string &key) {
	if (key.empty()) {
		return false;
	}

	const int bucket = static_cast<int>(hashKey(key) % bucketCount);
	Entry **link = &buckets[bucket];
	while (*link != nullptr) {
		if ((*link)->key == key) {
			Entry *removed = *link;
			*link = removed->next;
			delete removed;
			--entryCount;
			return true;
		}
		link = &(*link)->next;
	}
	return false;
}

int HashTable::size() const { return entryCount; }

bool HashTable::isEmpty() const { return entryCount == 0; }

void HashTable::clear() {
	for (int index = 0; index < bucketCount; ++index) {
		Entry *current = buckets[index];
		while (current != nullptr) {
			Entry *removed = current;
			current = current->next;
			delete removed;
		}
		buckets[index] = nullptr;
	}
	entryCount = 0;
}

} // namespace library_management
