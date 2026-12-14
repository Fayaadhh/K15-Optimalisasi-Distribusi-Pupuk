// K15 - Implementasi Linear Search manual.
#include "searching.h"

#include <string>

namespace k15 {

Node* linearSearchById(LinkedList& list, const std::string& id) {
    Node* cur = list.head();
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur; // ditemukan
        }
        cur = cur->next;
    }
    return nullptr; // tidak ditemukan
}

void linearSearchByNameContains(LinkedList& list, const std::string& needle,
                                std::vector<Node*>& out) {
    out.clear();
    if (needle.empty()) return;

    const std::string needleLower = toLowerAscii(needle);
    Node* cur = list.head();
    while (cur != nullptr) {
        const std::string nameLower = toLowerAscii(cur->data.nama_lokasi);
        bool found = false;
        if (needleLower.size() <= nameLower.size()) {
            // Pencarian substring manual (tanpa std::string::find untuk aturan RPS).
            for (std::size_t i = 0; i + needleLower.size() <= nameLower.size(); ++i) {
                bool match = true;
                for (std::size_t j = 0; j < needleLower.size(); ++j) {
                    if (nameLower[i + j] != needleLower[j]) {
                        match = false;
                        break;
                    }
                }
                if (match) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            out.push_back(cur);
        }
        cur = cur->next;
    }
}

} // namespace k15
