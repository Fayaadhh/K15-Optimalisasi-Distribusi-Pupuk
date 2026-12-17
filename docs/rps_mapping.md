# Pemetaan 6 Materi RPS — K15

| Materi RPS | Wajib | Implementasi nyata | File/Fungsi | Bukti eksekusi |
|---|---|---|---|---|
| Sorting manual | Ya | Selection Sort (bukan `std::sort`), tukar record via pointer | `src/sorting.cpp`: `selectionSortByRanking`, `selectionSortByDeficit`, `swapRecord`; dipakai `src/ranking.cpp`, `src/final_score.cpp` | Menu 10/13; test stage 05/10 PASS; parity V6 PASS |
| Searching manual | Ya | Linear Search by ID dan by nama substring case-insensitive (tanpa `std::find`) | `src/searching.cpp`: `linearSearchById`, `linearSearchByNameContains` | Menu 6/7; test stage 05/10 PASS; parity V3 PASS |
| Pointer | Ya | Node pointer `next`, parameter pointer, pointer return, pointer swap | `src/linked_list.h/.cpp` (`Node*`, head/next), `src/sorting.cpp` (`Candidate*`), `src/searching.cpp` return `Node*` | CRUD & sort berjalan; test stage 04/05/10 PASS |
| Linked List manual | Ya | Singly linked list manual (tanpa `std::list`) dengan insert/update/delete/traverse/clear | `src/linked_list.h/.cpp`: `insertBack/Front/After`, `updateById`, `deleteById/Front/Back`, `traverse`, `clear` | Menu 1-5,8,9; test stage 04 PASS (81 checks) |
| Stack LIFO manual | Ya | Array fixed-capacity stack push/pop/peek, undo CRUD | `src/action_stack.h/.cpp`: `ActionStack::push/pop/peek`, `undoLastAction` | Menu 14/17; test stage 09 PASS (42 checks) |
| Call Stack (fungsi bertingkat) | Ya | Rantai pemanggilan runtime dengan trace enter/exit | `src/final_score.cpp`: `showFinalRanking -> buildFinalRanking -> calculateFinalScores -> combineFinalScore` (+ `TraceScope`) | Menu 10 tampilkan trace; test stage 08/10 PASS |

Catatan: Semua struktur/algoritma inti diimplementasikan manual sesuai batasan AGENTS.md.
