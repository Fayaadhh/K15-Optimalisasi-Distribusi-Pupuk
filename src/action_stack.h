// K15 - Stack LIFO manual (array fixed-capacity) untuk riwayat aksi/undo.
// Tanpa std::stack. Data bersifat sintetis/fiktif untuk simulasi UAS.

#ifndef K15_ACTION_STACK_H
#define K15_ACTION_STACK_H

#include <cstddef>
#include <string>

#include "candidate.h"
#include "linked_list.h"

namespace k15 {

enum class ActionType { Add, Update, Delete, Load, Save, Clear };

const char* actionTypeName(ActionType type);

// Satu entri riwayat. Snapshot `before` menyimpan record lama untuk undo
// operasi Update/Delete. Operasi Add di-undo dengan menghapus record baru.
struct Action {
    ActionType type = ActionType::Load;
    std::string label;
    std::string id;
    Candidate before;
    bool has_snapshot = false;
    bool undoable = false;
};

class ActionStack {
public:
    static constexpr std::size_t CAPACITY = 64;

    ActionStack() = default;

    // Mengembalikan false jika penuh (overflow) tanpa mengubah isi stack.
    bool push(const Action& action);
    bool pop(Action& out);
    bool peek(Action& out) const;

    bool isEmpty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return CAPACITY; }
    void clear() { size_ = 0; }

    // Akses dari puncak (index 0 = top) untuk menampilkan riwayat LIFO.
    const Action* atFromTop(std::size_t index) const;

private:
    Action items_[CAPACITY];
    std::size_t size_ = 0;
};

struct UndoResult {
    bool ok = false;
    std::string message;
};

// Pop satu aksi teratas lalu terapkan kebalikannya pada linked list.
// Aksi Load/Save/Clear tidak dapat di-undo (dilaporkan jujur).
UndoResult undoLastAction(LinkedList& list, ActionStack& stack);

} // namespace k15

#endif // K15_ACTION_STACK_H
