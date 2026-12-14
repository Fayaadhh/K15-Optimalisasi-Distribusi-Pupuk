// K15 - Implementasi Singly Linked List manual dan operasi CRUD.

#include "linked_list.h"

#include <iomanip>
#include <ostream>

namespace k15 {

LinkedList::~LinkedList() {
    clear();
}

LinkedList::LinkedList(LinkedList&& other) noexcept : head_(other.head_) {
    other.head_ = nullptr;
}

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        other.head_ = nullptr;
    }
    return *this;
}

int LinkedList::count() const {
    int total = 0;
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        ++total;
    }
    return total;
}

bool LinkedList::idExistsExcept(const std::string& id, const Node* except) const {
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        if (cur == except) continue;
        if (cur->data.id == id) return true;
    }
    return false;
}

Node* LinkedList::findById(const std::string& id) const {
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        if (cur->data.id == id) return cur;
    }
    return nullptr;
}

bool LinkedList::containsId(const std::string& id) const {
    return findById(id) != nullptr;
}

Node* LinkedList::insertBack(const Candidate& c) {
    // Insert tidak membuat record parsial dan tidak menerima ID duplikat.
    if (idExistsExcept(c.id, nullptr)) return nullptr;

    Node* node = new Node(c);
    evaluateStatus(node->data);

    if (head_ == nullptr) {
        head_ = node;
        return node;
    }

    Node* tail = head_;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = node;
    return node;
}

Node* LinkedList::insertFront(const Candidate& c) {
    if (idExistsExcept(c.id, nullptr)) return nullptr;

    Node* node = new Node(c, head_);
    evaluateStatus(node->data);
    head_ = node;
    return node;
}

Node* LinkedList::insertAfter(const std::string& afterId, const Candidate& c) {
    if (idExistsExcept(c.id, nullptr)) return nullptr;

    Node* anchor = findById(afterId);
    if (anchor == nullptr) return nullptr;

    Node* node = new Node(c, anchor->next);
    evaluateStatus(node->data);
    anchor->next = node;
    return node;
}

bool LinkedList::updateById(const std::string& targetId, Candidate newData, std::string* error) {
    Node* target = findById(targetId);
    if (target == nullptr) {
        if (error != nullptr) *error = "ID tidak ditemukan: " + targetId;
        return false;
    }

    if (newData.id != targetId && idExistsExcept(newData.id, target)) {
        if (error != nullptr) *error = "ID duplikat: " + newData.id;
        return false;
    }

    evaluateStatus(newData);
    target->data = newData;
    return true;
}

bool LinkedList::deleteById(const std::string& id, Candidate* removed) {
    Node* prev = nullptr;
    Node* cur = head_;

    while (cur != nullptr) {
        if (cur->data.id == id) {
            if (removed != nullptr) *removed = cur->data;
            if (prev == nullptr) {
                head_ = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur; // putuskan tautan sebelum delete (tidak ada dangling pointer aktif)
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

bool LinkedList::deleteFront(Candidate* removed) {
    if (head_ == nullptr) return false;

    Node* oldHead = head_;
    if (removed != nullptr) *removed = oldHead->data;
    head_ = oldHead->next;
    delete oldHead;
    return true;
}

bool LinkedList::deleteBack(Candidate* removed) {
    if (head_ == nullptr) return false;

    if (head_->next == nullptr) {
        if (removed != nullptr) *removed = head_->data;
        delete head_;
        head_ = nullptr;
        return true;
    }

    Node* prev = head_;
    Node* cur = head_->next;
    while (cur->next != nullptr) {
        prev = cur;
        cur = cur->next;
    }

    if (removed != nullptr) *removed = cur->data;
    prev->next = nullptr;
    delete cur;
    return true;
}

void LinkedList::traverse(std::ostream& os) const {
    if (head_ == nullptr) {
        os << "(list kosong)\n";
        return;
    }

    printCandidateTableHeader(os);
    int index = 1;
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
        os << std::left << std::setw(4) << index;
        printCandidateRow(os, cur->data);
        ++index;
    }
}

void LinkedList::clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* next = cur->next; // simpan next sebelum delete
        delete cur;
        cur = next;
    }
    head_ = nullptr;
}

} // namespace k15
