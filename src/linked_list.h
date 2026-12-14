// K15 - Singly Linked List manual (head + next) untuk CRUD Candidate.
// Tanpa std::list. Semua node dialokasikan dengan new dan dibebaskan dengan delete.

#ifndef K15_LINKED_LIST_H
#define K15_LINKED_LIST_H

#include <iosfwd>
#include <string>

#include "candidate.h"

namespace k15 {

struct Node {
    Candidate data;
    Node* next;

    explicit Node(const Candidate& c, Node* nextNode = nullptr) : data(c), next(nextNode) {}
};

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList();

    // Cegah salinan dangkal (double free). Pindah kepemilikan didukung.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(LinkedList&& other) noexcept;

    Node* head() const { return head_; }
    bool isEmpty() const { return head_ == nullptr; }
    int count() const;

    // Pencarian node berdasarkan ID (penelusuran linear manual).
    Node* findById(const std::string& id) const;
    bool containsId(const std::string& id) const;

    // Insert. Mengembalikan nullptr jika ID duplikat.
    Node* insertBack(const Candidate& c);
    Node* insertFront(const Candidate& c);
    Node* insertAfter(const std::string& afterId, const Candidate& c);

    // Update seluruh field record yang ditemukan. Status divalidasi ulang.
    bool updateById(const std::string& targetId, Candidate newData, std::string* error = nullptr);

    // Delete di awal, tengah (by ID), dan akhir.
    bool deleteById(const std::string& id, Candidate* removed = nullptr);
    bool deleteFront(Candidate* removed = nullptr);
    bool deleteBack(Candidate* removed = nullptr);

    void traverse(std::ostream& os) const;
    void clear();

private:
    bool idExistsExcept(const std::string& id, const Node* except) const;
    Node* head_ = nullptr;
};

} // namespace k15

#endif // K15_LINKED_LIST_H
