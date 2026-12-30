#include "library_management/data_structures/binary_search_tree.h"

#include <memory>

namespace library_management {

BinarySearchTree::Node::Node(const std::string &key, const std::string &value)
		: key(key), value(value), left(nullptr), right(nullptr) {}

BinarySearchTree::BinarySearchTree() : root(nullptr), nodeCount(0) {}

BinarySearchTree::~BinarySearchTree() { clear(); }

bool BinarySearchTree::insert(const std::string &key, const std::string &value) {
	Node **link = &root;
	while (*link != nullptr) {
		if (key == (*link)->key && value == (*link)->value) {
			return false;
		}
		if (key < (*link)->key || (key == (*link)->key && value < (*link)->value)) {
			link = &(*link)->left;
		} else {
			link = &(*link)->right;
		}
	}
	*link = new Node(key, value);
	++nodeCount;
	return true;
}

bool BinarySearchTree::remove(const std::string &key, const std::string &value) {
	Node **link = &root;
	while (*link != nullptr &&
				 ((*link)->key != key || (*link)->value != value)) {
		if (key < (*link)->key || (key == (*link)->key && value < (*link)->value)) {
			link = &(*link)->left;
		} else {
			link = &(*link)->right;
		}
	}
	if (*link == nullptr) {
		return false;
	}

	Node *removed = *link;
	if (removed->left == nullptr) {
		*link = removed->right;
	} else if (removed->right == nullptr) {
		*link = removed->left;
	} else {
		Node **successorLink = &removed->right;
		while ((*successorLink)->left != nullptr) {
			successorLink = &(*successorLink)->left;
		}
		Node *successor = *successorLink;
		removed->key.swap(successor->key);
		removed->value.swap(successor->value);
		*successorLink = successor->right;
		delete successor;
		--nodeCount;
		return true;
	}
	delete removed;
	--nodeCount;
	return true;
}

bool BinarySearchTree::findFirst(const std::string &key,
																 std::string &value) const {
	const Node *current = root;
	const Node *candidate = nullptr;
	while (current != nullptr) {
		if (key < current->key) {
			current = current->left;
		} else if (key > current->key) {
			current = current->right;
		} else {
			candidate = current;
			current = current->left;
		}
	}
	if (candidate == nullptr) {
		return false;
	}
	value = candidate->value;
	return true;
}

bool BinarySearchTree::contains(const std::string &key,
																const std::string &value) const {
	const Node *current = root;
	while (current != nullptr) {
		if (key == current->key && value == current->value) {
			return true;
		}
		if (key < current->key || (key == current->key && value < current->value)) {
			current = current->left;
		} else {
			current = current->right;
		}
	}
	return false;
}

bool BinarySearchTree::copyInOrder(std::string *keys, std::string *values,
																	 int capacity, int &written) const {
	written = 0;
	if (keys == nullptr || values == nullptr || capacity < nodeCount) {
		return false;
	}

	std::unique_ptr<const Node *[]> stack(new const Node *[nodeCount]);
	int stackSize = 0;
	const Node *current = root;
	while (current != nullptr || stackSize > 0) {
		while (current != nullptr) {
			stack[stackSize++] = current;
			current = current->left;
		}
		current = stack[--stackSize];
		keys[written] = current->key;
		values[written] = current->value;
		++written;
		current = current->right;
	}
	return true;
}

int BinarySearchTree::size() const { return nodeCount; }

void BinarySearchTree::clear() {
	while (root != nullptr) {
		if (root->left != nullptr) {
			Node *left = root->left;
			root->left = left->right;
			left->right = root;
			root = left;
		} else {
			Node *removed = root;
			root = root->right;
			delete removed;
		}
	}
	root = nullptr;
	nodeCount = 0;
}

} // namespace library_management
