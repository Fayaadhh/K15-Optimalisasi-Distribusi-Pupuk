// K15 - Implementasi Linear Search manual.
#include "searching.h"

#include <cctype>
#include <string>

namespace k15 {

namespace {
std::string toLowerAsciiLocal(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return out;
}
} // namespace

Node* linearSearchById(LinkedList& list, const std::string& id) {
    // Traversal linear manual di linked list.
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

    const std::string needleLower = toLowerAsciiLocal(needle);
    Node* cur = list.head();
    while (cur != nullptr) {
        const std::string nameLower = toLowerAsciiLocal(cur->data.nama_lokasi);
        // Pencarian substring manual (tanpa std::string::find untuk aturan RPS).
        // Gunakan perbandingan char-by-char sederhana.
        bool found = false;
        if (!needleLower.empty() && needleLower.size() <= nameLower.size()) {
            for (size_t i = 0; i + needleLower.size() <= nameLower.size(); ++i) {
                bool match = true;
                for (size_t j = 0; j < needleLower.size(); ++j) {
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
        } else if (needleLower.size() > nameLower.size()) {
            // tidak mungkin substring
            found = false;
        } else {
            found = false;
        }

        if (found) {
            out.push_back(cur);
        }
        cur = cur->next;
    }
}

} // namespace k15