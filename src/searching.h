// K15 - Searching manual (Linear Search). Tanpa std::find.
#ifndef K15_SEARCHING_H
#define K15_SEARCHING_H

#include <string>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

namespace k15 {

// Linear Search manual berdasarkan ID (tepat 1). Kembalikan pointer node atau nullptr.
Node* linearSearchById(LinkedList& list, const std::string& id);

// Linear Search manual berdasarkan atribut domain relevan: nama_lokasi (substring, case-insensitive).
// Kumpulkan semua hasil (tidak berhenti di pertama).
void linearSearchByNameContains(LinkedList& list, const std::string& needle,
                                std::vector<Node*>& out);

} // namespace k15

#endif // K15_SEARCHING_H