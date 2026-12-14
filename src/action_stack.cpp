// K15 - Implementasi Stack LIFO manual dan undo CRUD sederhana.

#include "action_stack.h"

#include <utility>

namespace k15 {

const char* actionTypeName(ActionType type) {
    switch (type) {
        case ActionType::Add: return "ADD";
        case ActionType::Update: return "UPDATE";
        case ActionType::Delete: return "DELETE";
        case ActionType::Load: return "LOAD";
        case ActionType::Save: return "SAVE";
        case ActionType::Clear: return "CLEAR";
    }
    return "?";
}

bool ActionStack::push(const Action& action) {
    if (size_ >= CAPACITY) return false; // overflow
    items_[size_] = action;
    ++size_;
    return true;
}

bool ActionStack::pop(Action& out) {
    if (size_ == 0) return false;
    --size_;
    out = items_[size_];
    return true;
}

bool ActionStack::peek(Action& out) const {
    if (size_ == 0) return false;
    out = items_[size_ - 1];
    return true;
}

const Action* ActionStack::atFromTop(std::size_t index) const {
    if (index >= size_) return nullptr;
    return &items_[size_ - 1 - index];
}

UndoResult undoLastAction(LinkedList& list, ActionStack& stack) {
    UndoResult result;
    Action action;
    if (!stack.pop(action)) {
        result.message = "Riwayat kosong; tidak ada aksi untuk di-undo.";
        return result;
    }

    if (!action.undoable) {
        result.message = "Aksi " + std::string(actionTypeName(action.type)) +
                         " (" + action.label + ") tidak dapat di-undo.";
        return result;
    }

    switch (action.type) {
        case ActionType::Add: {
            Candidate removed;
            if (list.deleteById(action.id, &removed)) {
                result.ok = true;
                result.message = "Undo ADD: record " + action.id + " dihapus kembali.";
            } else {
                result.message = "Undo ADD gagal: record " + action.id + " tidak ditemukan.";
            }
            break;
        }
        case ActionType::Update: {
            std::string error;
            if (list.updateById(action.id, action.before, &error)) {
                result.ok = true;
                result.message = "Undo UPDATE: record " + action.id + " dipulihkan ke nilai lama.";
            } else {
                result.message = "Undo UPDATE gagal: " + error;
            }
            break;
        }
        case ActionType::Delete: {
            if (list.insertBack(action.before) != nullptr) {
                result.ok = true;
                result.message = "Undo DELETE: record " + action.before.id +
                                 " dipulihkan (ditambahkan di akhir list).";
            } else {
                result.message = "Undo DELETE gagal: ID " + action.before.id +
                                 " sudah ada (duplikat).";
            }
            break;
        }
        case ActionType::Load:
        case ActionType::Save:
        case ActionType::Clear:
            result.message = "Aksi " + std::string(actionTypeName(action.type)) +
                             " tidak dapat di-undo.";
            break;
    }
    return result;
}

} // namespace k15
